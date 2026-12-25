#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
#include <ArduinoOTA.h>
#include <PubSubClient.h>
#include <mbedtls/md.h>
#include <esp_sleep.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "effects.h"
#include "sticker_dog_png.h"
#include "web_ui.h"

// ======================== ГЛОБАЛЬНЫЕ ОБЪЕКТЫ =============================
Adafruit_NeoPixel stripTop(LEDS_PER_RING, PIN_RING_TOP, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel stripBottom(LEDS_PER_RING, PIN_RING_BOTTOM, NEO_GRB + NEO_KHZ800);
MonsterEffects    effects(stripTop, stripBottom);

WebServer    server(80);
DNSServer    dnsServer;
WiFiClient   espWifiClient;
PubSubClient mqtt(espWifiClient);
Preferences  prefs;

LampState      lamp;
UserProfile    profile;
LampPreset     presets[4] = {};
WifiCredential savedWifi[MAX_WIFI_SLOTS] = {};

static const char* AP_SSID     = "Monster-Lamp";
static const char* AP_PASS     = "monster123";
static const char* MQTT_BROKER = "broker.emqx.io";
static constexpr uint16_t MQTT_PORT = 1883;

// Криптографическая авторизация SHA-256("MonsterAuth-v3:" + lower(login) + ":" + pass)
// Первые 24 hex-символа -> приватный MQTT канал; следующие 24 символа -> секретный токен команд!
String authHash64   = "";
String channelId    = "";
String cmdToken     = "";
String topicState   = "";
String topicCmd     = "";
uint32_t physicalResetUntilMs = 0; // Окно 5 минут после 5 касаний по банке для сброса забытого пароля

enum WifiConnTestState : uint8_t { WCONN_IDLE = 0, WCONN_TRYING = 1, WCONN_OK = 2, WCONN_FAIL = 3 };
WifiConnTestState wifiTestState = WCONN_IDLE;
String   pendingSsid         = "";
uint32_t wifiTryStartMs      = 0;
bool     apActive            = false;
uint32_t apKeepAliveUntil    = 0;
uint32_t staConnectedMs      = 0;
uint32_t staLostSinceMs      = 0;
uint32_t lastAutoReconnectMs = 0;

uint32_t lastMqttTryMs       = 0;
uint32_t lastMqttPubMs       = 0;
bool     mqttStateDirty      = false;
float    chipTempC           = 34.0f;
uint32_t lastTempReadMs      = 0;

bool     prefsDirty          = false;
uint32_t prefsChangedMs      = 0;

uint32_t timerStartMs        = 0;
uint32_t timerDurationMs     = 0;

bool     touchRawLast        = false;
bool     touchStable         = false;
uint32_t touchEdgeMs         = 0;
uint32_t touchPressMs        = 0;
uint32_t touchReleaseMs      = 0;
uint8_t  clickCount          = 0;
bool     isHolding           = false;
int8_t   dimDirection        = 1;
float    dimAccumulator      = 170.0f;
uint32_t lastHoldStepMs      = 0;
uint32_t totalTouches        = 0;
uint32_t lastTouchEventMs    = 0;

uint32_t lastKeepAliveMs     = 0;
bool     keepAliveActive     = false;
uint32_t ledBlinkOffMs       = 0;

float    batVoltage          = 0.0f;
uint32_t lastBatReadMs       = 0;

// ======================== КРИПТОГРАФИЯ И ПРОФИЛЬ =========================
String sha256Hex(const String& input) {
    uint8_t hash[32];
    mbedtls_md_context_t ctx;
    mbedtls_md_init(&ctx);
    mbedtls_md_setup(&ctx, mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), 0);
    mbedtls_md_starts(&ctx);
    mbedtls_md_update(&ctx, (const unsigned char*)input.c_str(), input.length());
    mbedtls_md_finish(&ctx, hash);
    mbedtls_md_free(&ctx);
    char hex[65];
    for (int i = 0; i < 32; i++) {
        snprintf(hex + i * 2, 3, "%02x", hash[i]);
    }
    return String(hex);
}

String computeAuthHash(const String& login, const String& pass) {
    String low = login;
    low.trim();
    low.toLowerCase();
    return sha256Hex("MonsterAuth-v3:" + low + ":" + pass);
}

void deriveAuthChannels() {
    if (authHash64.length() != 64) {
        authHash64 = computeAuthHash("monster", "monster123");
    }
    channelId  = authHash64.substring(0, 24);
    cmdToken   = authHash64.substring(24, 48);
    topicState = "ml3/" + channelId + "/state";
    topicCmd   = "ml3/" + channelId + "/cmd";
}

void saveProfileToNvs() {
    prefs.begin("monster", false);
    prefs.putString("alogin", profile.login);
    prefs.putString("ahash",  authHash64);
    prefs.putString("pname",  profile.displayName);
    prefs.putUChar("pava",    profile.avatarId);
    prefs.putUChar("pskin",   profile.canSkin);
    prefs.end();
}

// Смена логина/хэша пароля с очисткой старого MQTT-топика и мгновенным переподключением!
void applyNewCredentials(const String& newLogin, const String& newHash64) {
    if (newLogin.length() < 2 || newHash64.length() != 64) return;
    String cleanLogin = newLogin;
    cleanLogin.trim();
    cleanLogin.toLowerCase();

    String oldTopicState = topicState;
    String oldTopicCmd   = topicCmd;

    memset(profile.login, 0, sizeof(profile.login));
    strncpy(profile.login, cleanLogin.c_str(), sizeof(profile.login) - 1);
    authHash64 = newHash64;
    authHash64.toLowerCase();

    deriveAuthChannels();
    saveProfileToNvs();

    if (mqtt.connected()) {
        // Стираем retained-состояние в старом канале, чтобы старые сессии мгновенно закрылись
        mqtt.publish(oldTopicState.c_str(), "", true);
        mqtt.unsubscribe(oldTopicCmd.c_str());
        mqtt.disconnect();
    }
    lastMqttTryMs = 0;
    mqttStateDirty = true;
    Serial.printf("[AUTH] Доступ обновлён! Новый логин: '%s'\n", profile.login);
}

// ======================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ========================
void pulseStatusLed(uint16_t durationMs = 45) {
    if (!lamp.statusLedEnable) {
        digitalWrite(PIN_ONBOARD_LED, HIGH);
        return;
    }
    digitalWrite(PIN_ONBOARD_LED, LOW);
    ledBlinkOffMs = millis() + durationMs;
}

RGBColor hexToRgb(const String& hex) {
    String clean = hex;
    if (clean.startsWith("#")) clean.remove(0, 1);
    if (clean.length() != 6) return {57, 255, 20};
    uint32_t val = strtoul(clean.c_str(), nullptr, 16);
    return {(uint8_t)((val >> 16) & 0xFF), (uint8_t)((val >> 8) & 0xFF), (uint8_t)(val & 0xFF)};
}

void rgbToHexNoHash(RGBColor c, char* out7) { snprintf(out7, 7, "%02x%02x%02x", c.r, c.g, c.b); }
void rgbToHex(RGBColor c, char* out8)       { snprintf(out8, 8, "#%02x%02x%02x", c.r, c.g, c.b); }

void jsonEscape(const char* src, char* dst, size_t maxLen) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 3 < maxLen; i++) {
        char c = src[i];
        if (c == '"' || c == '\\') { dst[j++] = '\\'; dst[j++] = c; }
        else if ((uint8_t)c >= 0x20) { dst[j++] = c; }
    }
    dst[j] = '\0';
}

void markStateChanged(bool saveToNvs = true) {
    mqttStateDirty = true;
    if (saveToNvs) {
        prefsDirty = true;
        prefsChangedMs = millis();
    }
}

void armSleepTimer(uint16_t minutes) {
    lamp.timerMinutes = minutes;
    if (minutes > 0) {
        timerStartMs = millis();
        timerDurationMs = (uint32_t)minutes * 60000UL;
    } else {
        timerDurationMs = 0;
    }
}

uint8_t countSavedWifi() {
    uint8_t c = 0;
    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) if (savedWifi[i].ssid[0] != '\0') c++;
    return c;
}

void saveWifiProfilesToNvs() {
    prefs.begin("monster", false);
    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
        char ks[10], kp[10];
        snprintf(ks, sizeof(ks), "ws%u", i);
        snprintf(kp, sizeof(kp), "wp%u", i);
        prefs.putString(ks, savedWifi[i].ssid);
        prefs.putString(kp, savedWifi[i].pass);
    }
    prefs.end();
}

void upsertWifiProfile(const String& ssid, const String& pass) {
    if (ssid.length() == 0) return;
    int existing = -1;
    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
        if (ssid.equals(savedWifi[i].ssid)) { existing = i; break; }
    }
    if (existing == 0) {
        strncpy(savedWifi[0].pass, pass.c_str(), 64);
    } else {
        int shiftFrom = (existing > 0) ? existing : (MAX_WIFI_SLOTS - 1);
        for (int i = shiftFrom; i > 0; i--) savedWifi[i] = savedWifi[i - 1];
        memset(&savedWifi[0], 0, sizeof(WifiCredential));
        strncpy(savedWifi[0].ssid, ssid.c_str(), 32);
        strncpy(savedWifi[0].pass, pass.c_str(), 64);
    }
    saveWifiProfilesToNvs();
}

void loadSettings() {
    prefs.begin("monster", false);
    lamp.powerOn         = prefs.getBool("on", true);
    lamp.effect          = prefs.getUChar("fx", FX_TOXIC);
    if (lamp.effect >= FX_COUNT) lamp.effect = FX_TOXIC;
    lamp.brightness      = prefs.getUChar("bri", 170);
    lamp.speed           = prefs.getUChar("spd", 128);
    lamp.colorTop.r      = prefs.getUChar("tr", 57);
    lamp.colorTop.g      = prefs.getUChar("tg", 255);
    lamp.colorTop.b      = prefs.getUChar("tb", 20);
    lamp.colorBottom.r   = prefs.getUChar("br", 20);
    lamp.colorBottom.g   = prefs.getUChar("bg", 200);
    lamp.colorBottom.b   = prefs.getUChar("bb", 0);
    lamp.splitColors     = prefs.getBool("split", false);
    lamp.maxCurrentMa    = prefs.getUShort("maxMa", DEFAULT_MAX_MA);
    lamp.keepAliveEnable = prefs.getBool("ka", true);
    lamp.statusLedEnable = prefs.getBool("sled", true);
    lamp.batAdcEnable    = prefs.getBool("adc", false);
    lamp.autoHideAp      = prefs.getBool("autoAp", true);
    lamp.cloudEnable     = prefs.getBool("cloud", true);

    if (prefs.getBytesLength("pix") == sizeof(lamp.studioLeds)) {
        prefs.getBytes("pix", lamp.studioLeds, sizeof(lamp.studioLeds));
    }

    // Профиль и авторизация (дефолт из коробки: monster / monster123)
    String lg = prefs.getString("alogin", "monster");
    String dn = prefs.getString("pname", "name");
    if (dn.length() == 0 || dn == "Тимофей" || dn == "Timofey") {
        dn = "name";
        prefs.putString("pname", "name");
    }
    strncpy(profile.login, lg.c_str(), sizeof(profile.login) - 1);
    strncpy(profile.displayName, dn.c_str(), sizeof(profile.displayName) - 1);
    profile.avatarId = prefs.getUChar("pava", 0);
    profile.canSkin  = prefs.getUChar("pskin", 0);

    authHash64 = prefs.getString("ahash", "");
    if (authHash64.length() != 64) {
        authHash64 = computeAuthHash(profile.login, "monster123");
        prefs.putString("ahash", authHash64);
    }
    deriveAuthChannels();

    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
        char ks[10], kp[10];
        snprintf(ks, sizeof(ks), "ws%u", i);
        snprintf(kp, sizeof(kp), "wp%u", i);
        strncpy(savedWifi[i].ssid, prefs.getString(ks, "").c_str(), 32);
        strncpy(savedWifi[i].pass, prefs.getString(kp, "").c_str(), 64);
    }

    for (uint8_t i = 0; i < 4; i++) {
        char key[12]; snprintf(key, sizeof(key), "pre%u", i);
        if (prefs.getBytesLength(key) == sizeof(LampPreset)) {
            prefs.getBytes(key, &presets[i], sizeof(LampPreset));
        }
    }
    prefs.end();
    dimAccumulator = lamp.brightness;
}

void commitSettingsIfNeeded() {
    if (!prefsDirty || (millis() - prefsChangedMs < 2500)) return;
    prefsDirty = false;
    prefs.begin("monster", false);
    prefs.putBool("on", lamp.powerOn);
    prefs.putUChar("fx", lamp.effect);
    prefs.putUChar("bri", lamp.brightness);
    prefs.putUChar("spd", lamp.speed);
    prefs.putUChar("tr", lamp.colorTop.r);
    prefs.putUChar("tg", lamp.colorTop.g);
    prefs.putUChar("tb", lamp.colorTop.b);
    prefs.putUChar("br", lamp.colorBottom.r);
    prefs.putUChar("bg", lamp.colorBottom.g);
    prefs.putUChar("bb", lamp.colorBottom.b);
    prefs.putBool("split", lamp.splitColors);
    prefs.putUShort("maxMa", lamp.maxCurrentMa);
    prefs.putBool("ka", lamp.keepAliveEnable);
    prefs.putBool("sled", lamp.statusLedEnable);
    prefs.putBool("adc", lamp.batAdcEnable);
    prefs.putBool("autoAp", lamp.autoHideAp);
    prefs.putBool("cloud", lamp.cloudEnable);
    prefs.putBytes("pix", lamp.studioLeds, sizeof(lamp.studioLeds));
    prefs.end();
}

// ======================== УПРАВЛЕНИЕ WI-FI И AP ==========================
void enableSetupAp(uint32_t holdDurationMs = 300000UL) {
    apKeepAliveUntil = millis() + holdDurationMs;
    if (!apActive) {
        WiFi.mode(WIFI_AP_STA);
        WiFi.setTxPower(WIFI_POWER_8_5dBm);
        WiFi.softAP(AP_SSID, AP_PASS, 6, 0, 4);
        delay(60);
        dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
        dnsServer.start(53, "*", WiFi.softAPIP());
        apActive = true;
    }
}

void disableSetupAp() {
    if (apActive) {
        dnsServer.stop();
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        WiFi.setTxPower(WIFI_POWER_8_5dBm);
        apActive = false;
    }
}

bool connectBestSavedWifi() {
    if (countSavedWifi() == 0) return false;
    int n = WiFi.scanNetworks(false, false, false, 180);
    int bestSlot = -1, bestRssi = -999;
    for (int i = 0; i < n; i++) {
        String s = WiFi.SSID(i);
        int rssi = WiFi.RSSI(i);
        for (uint8_t slot = 0; slot < MAX_WIFI_SLOTS; slot++) {
            if (savedWifi[slot].ssid[0] != '\0' && s.equals(savedWifi[slot].ssid) && rssi > bestRssi) {
                bestRssi = rssi;
                bestSlot = slot;
            }
        }
    }
    WiFi.scanDelete();
    if (bestSlot < 0) {
        if (savedWifi[0].ssid[0] != '\0') bestSlot = 0;
        else return false;
    }
    WiFi.begin(savedWifi[bestSlot].ssid, savedWifi[bestSlot].pass);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - t0 < 5500)) delay(100);
    if (WiFi.status() == WL_CONNECTED) {
        staConnectedMs = millis();
        return true;
    }
    return false;
}

void updateWifiManager() {
    const uint32_t now = millis();
    const bool staOk = (WiFi.status() == WL_CONNECTED);

    if (wifiTestState == WCONN_TRYING) {
        if (staOk && WiFi.SSID().equals(pendingSsid)) {
            wifiTestState = WCONN_OK;
            staConnectedMs = now;
            apKeepAliveUntil = now + AP_AUTO_HIDE_MS;
            markStateChanged(false);
        } else if (now - wifiTryStartMs > 9500) {
            wifiTestState = WCONN_FAIL;
        }
    }

    if (staOk) {
        staLostSinceMs = 0;
        if (apActive && lamp.autoHideAp && now > apKeepAliveUntil && WiFi.softAPgetStationNum() == 0) {
            disableSetupAp();
        }
    } else {
        if (staLostSinceMs == 0) staLostSinceMs = now;
        if (!apActive && (now - staLostSinceMs >= STA_LOST_FALLBACK_MS)) {
            enableSetupAp(300000UL);
        }
        if (wifiTestState != WCONN_TRYING && countSavedWifi() > 0 &&
            (!apActive || WiFi.softAPgetStationNum() == 0) &&
            (now - lastAutoReconnectMs >= 40000UL)) {
            lastAutoReconnectMs = now;
            WiFi.reconnect();
        }
    }
}

// ======================== URL-DECODE И ПРИМЕНЕНИЕ КОМАНД =================
String urlDecode(const String& str) {
    String ret;
    ret.reserve(str.length());
    for (unsigned int i = 0; i < str.length(); i++) {
        char c = str[i];
        if (c == '+') ret += ' ';
        else if (c == '%' && i + 2 < str.length()) {
            char hex[3] = {str[i + 1], str[i + 2], 0};
            ret += (char)strtol(hex, nullptr, 16);
            i += 2;
        } else ret += c;
    }
    return ret;
}

void applyKeyValParam(const String& k, const String& v) {
    if (k == "on")         lamp.powerOn = (v.toInt() != 0);
    else if (k == "fx")    lamp.effect = constrain(v.toInt(), 0, FX_COUNT - 1);
    else if (k == "bri")   { lamp.brightness = constrain(v.toInt(), 2, 255); dimAccumulator = lamp.brightness; }
    else if (k == "spd")   lamp.speed = constrain(v.toInt(), 0, 255);
    else if (k == "top")   lamp.colorTop = hexToRgb(v);
    else if (k == "bot")   lamp.colorBottom = hexToRgb(v);
    else if (k == "split") lamp.splitColors = (v.toInt() != 0);
    else if (k == "tmr")   armSleepTimer((uint16_t)constrain(v.toInt(), 0, 720));
    else if (k == "maxMa") lamp.maxCurrentMa = constrain(v.toInt(), MIN_MAX_MA, MAX_MAX_MA);
    else if (k == "ka")    lamp.keepAliveEnable = (v.toInt() != 0);
    else if (k == "led")   lamp.statusLedEnable = (v.toInt() != 0);
    else if (k == "adc")   lamp.batAdcEnable = (v.toInt() != 0);
    else if (k == "autoAp") lamp.autoHideAp = (v.toInt() != 0);
    else if (k == "cloud") lamp.cloudEnable = (v.toInt() != 0);
    else if (k == "pname") {
        memset(profile.displayName, 0, sizeof(profile.displayName));
        strncpy(profile.displayName, v.c_str(), sizeof(profile.displayName) - 1);
        saveProfileToNvs();
    } else if (k == "pava") {
        profile.avatarId = constrain(v.toInt(), 0, 5);
        saveProfileToNvs();
    } else if (k == "pskin") {
        profile.canSkin = constrain(v.toInt(), 0, 4);
        saveProfileToNvs();
    } else if (k == "pix") {
        int sep = v.indexOf(':');
        if (sep > 0) {
            uint8_t idx = constrain(v.substring(0, sep).toInt(), 0, TOTAL_LEDS - 1);
            lamp.studioLeds[idx] = hexToRgb(v.substring(sep + 1));
        }
    } else if (k == "pixfill") {
        int sep = v.indexOf(':');
        if (sep > 0) {
            uint8_t ring = constrain(v.substring(0, sep).toInt(), 0, 1);
            RGBColor c = hexToRgb(v.substring(sep + 1));
            for (uint8_t i = 0; i < LEDS_PER_RING; i++) lamp.studioLeds[ring * 8 + i] = c;
        }
    } else if (k == "preset_save") {
        uint8_t slot = constrain(v.toInt(), 0, 3);
        presets[slot] = {true, lamp.effect, lamp.brightness, lamp.speed, lamp.colorTop, lamp.colorBottom, lamp.splitColors};
        char key[12]; snprintf(key, sizeof(key), "pre%u", slot);
        prefs.begin("monster", false); prefs.putBytes(key, &presets[slot], sizeof(LampPreset)); prefs.end();
    } else if (k == "preset_load") {
        uint8_t slot = constrain(v.toInt(), 0, 3);
        if (presets[slot].valid) {
            lamp.powerOn = true; lamp.effect = presets[slot].effect;
            lamp.brightness = presets[slot].brightness; lamp.speed = presets[slot].speed;
            lamp.colorTop = presets[slot].colorTop; lamp.colorBottom = presets[slot].colorBottom;
            lamp.splitColors = presets[slot].splitColors; dimAccumulator = lamp.brightness;
        }
    } else if (k == "force_ap") {
        enableSetupAp(300000UL);
        effects.triggerBeacon({0, 210, 255}, 3);
    }
}

// ======================== СБОРКА JSON СОСТОЯНИЯ ==========================
String buildStateJson() {
    char topHex[8], botHex[8], pTopHex[8], pBotHex[8];
    rgbToHex(lamp.colorTop, topHex);
    rgbToHex(lamp.colorBottom, botHex);
    rgbToHex(effects.previewTop(), pTopHex);
    rgbToHex(effects.previewBottom(), pBotHex);

    char pixStr[TOTAL_LEDS * 7 + 2];
    int pos = 0;
    for (uint8_t i = 0; i < TOTAL_LEDS; i++) {
        char h[7]; rgbToHexNoHash(lamp.studioLeds[i], h);
        pos += snprintf(pixStr + pos, sizeof(pixStr) - pos, "%s%s", (i > 0 ? "," : ""), h);
    }

    uint32_t tmrRemSec = 0;
    if (lamp.powerOn && timerDurationMs > 0) {
        uint32_t el = millis() - timerStartMs;
        if (el < timerDurationMs) tmrRemSec = (timerDurationMs - el) / 1000UL;
    }

    bool staOk = (WiFi.status() == WL_CONNECTED);
    String staIp = staOk ? WiFi.localIP().toString() : "";
    String staSsid = staOk ? WiFi.SSID() : "";
    int rssi = staOk ? WiFi.RSSI() : 0;
    uint32_t touchAgo = (totalTouches > 0) ? ((millis() - lastTouchEventMs) / 1000UL) : 0;
    bool physResetReady = (physicalResetUntilMs > millis());

    uint8_t batPct = 0;
    if (batVoltage >= 4.16f) batPct = 100;
    else if (batVoltage > 3.10f) batPct = (uint8_t)constrain((batVoltage - 3.10f) * 94.0f, 0.0f, 100.0f);

    char escLogin[52], escName[70], escSsid[70], escS0[70], escS1[70], escS2[70];
    jsonEscape(profile.login, escLogin, sizeof(escLogin));
    jsonEscape(profile.displayName, escName, sizeof(escName));
    jsonEscape(staSsid.c_str(), escSsid, sizeof(escSsid));
    jsonEscape(savedWifi[0].ssid, escS0, sizeof(escS0));
    jsonEscape(savedWifi[1].ssid, escS1, sizeof(escS1));
    jsonEscape(savedWifi[2].ssid, escS2, sizeof(escS2));

    char buf[1150];
    snprintf(buf, sizeof(buf),
        "{\"online\":true,\"login\":\"%s\",\"pname\":\"%s\",\"pava\":%u,\"pskin\":%u,"
        "\"physReset\":%s,\"on\":%s,\"fx\":%u,\"bri\":%u,\"spd\":%u,"
        "\"top\":\"%s\",\"bot\":\"%s\",\"pTop\":\"%s\",\"pBot\":\"%s\","
        "\"split\":%s,\"tmr\":%u,\"tmrRem\":%lu,"
        "\"maxMa\":%u,\"ledMa\":%u,\"ka\":%s,\"led\":%s,\"adc\":%s,"
        "\"autoAp\":%s,\"cloud\":%s,\"mqttOk\":%s,"
        "\"batV\":%.2f,\"batPct\":%u,\"tempC\":%.1f,\"rssi\":%d,"
        "\"uptime\":%lu,\"touches\":%lu,\"lastTouchAgo\":%lu,"
        "\"apOn\":%s,\"staOk\":%s,\"staSsid\":\"%s\",\"staIp\":\"%s\","
        "\"savedCount\":%u,\"savedNets\":[\"%s\",\"%s\",\"%s\"],"
        "\"presets\":[%u,%u,%u,%u],\"pix\":\"%s\"}",
        escLogin, escName, profile.avatarId, profile.canSkin,
        physResetReady ? "true" : "false",
        lamp.powerOn ? "true" : "false", lamp.effect, lamp.brightness, lamp.speed,
        topHex, botHex, pTopHex, pBotHex,
        lamp.splitColors ? "true" : "false", lamp.timerMinutes, (unsigned long)tmrRemSec,
        lamp.maxCurrentMa, effects.estimatedLedCurrentMa(),
        lamp.keepAliveEnable ? "true" : "false",
        lamp.statusLedEnable ? "true" : "false",
        lamp.batAdcEnable ? "true" : "false",
        lamp.autoHideAp ? "true" : "false",
        lamp.cloudEnable ? "true" : "false",
        mqtt.connected() ? "true" : "false",
        batVoltage, batPct, chipTempC, rssi,
        (unsigned long)(millis() / 1000UL),
        (unsigned long)totalTouches, (unsigned long)touchAgo,
        apActive ? "true" : "false", staOk ? "true" : "false",
        escSsid, staIp.c_str(),
        countSavedWifi(), escS0, escS1, escS2,
        presets[0].valid ? 1 : 0, presets[1].valid ? 1 : 0, presets[2].valid ? 1 : 0, presets[3].valid ? 1 : 0,
        pixStr
    );
    return String(buf);
}

// ======================== ПРОВЕРКА ТОКЕНА АВТОРИЗАЦИИ ====================
bool isHttpAuthorized() {
    if (server.hasArg("tok") && server.arg("tok") == cmdToken) return true;
    if (server.hasHeader("X-Monster-Token") && server.header("X-Monster-Token") == cmdToken) return true;
    return false;
}

// ======================== MQTT ЗАЩИЩЁННЫЙ КАНАЛ ==========================
void onMqttMessage(char* topic, byte* payload, unsigned int length) {
    (void)topic;
    String msg;
    msg.reserve(length + 1);
    for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

    // Сначала проверяем подпись tok=<cmdToken>
    String providedTok = "";
    String newLogin = "";
    String newHash = "";

    int start = 0;
    while (start < (int)msg.length()) {
        int amp = msg.indexOf('&', start);
        if (amp < 0) amp = msg.length();
        String pair = msg.substring(start, amp);
        int eq = pair.indexOf('=');
        if (eq > 0) {
            String k = pair.substring(0, eq);
            String v = urlDecode(pair.substring(eq + 1));
            if (k == "tok") providedTok = v;
            else if (k == "new_login") newLogin = v;
            else if (k == "new_hash")  newHash = v;
        }
        start = amp + 1;
    }

    if (providedTok != cmdToken) {
        Serial.println("[AUTH] Отклонён MQTT пакет с неверным токеном");
        return;
    }

    // Если запрошена смена логина и пароля из вкладки Профиль
    if (newLogin.length() >= 2 && newHash.length() == 64) {
        // Применяем сопутствующие поля профиля перед переключением канала
        start = 0;
        while (start < (int)msg.length()) {
            int amp = msg.indexOf('&', start);
            if (amp < 0) amp = msg.length();
            String pair = msg.substring(start, amp);
            int eq = pair.indexOf('=');
            if (eq > 0) {
                String k = pair.substring(0, eq);
                if (k == "pname" || k == "pava" || k == "pskin") {
                    applyKeyValParam(k, urlDecode(pair.substring(eq + 1)));
                }
            }
            start = amp + 1;
        }
        effects.triggerBeacon({57, 255, 20}, 2);
        applyNewCredentials(newLogin, newHash);
        return;
    }

    // Обычные команды управления
    start = 0;
    bool needSave = false;
    while (start < (int)msg.length()) {
        int amp = msg.indexOf('&', start);
        if (amp < 0) amp = msg.length();
        String pair = msg.substring(start, amp);
        int eq = pair.indexOf('=');
        if (eq > 0) {
            String k = pair.substring(0, eq);
            if (k != "tok" && k != "ping") {
                applyKeyValParam(k, urlDecode(pair.substring(eq + 1)));
                needSave = true;
            }
        }
        start = amp + 1;
    }
    pulseStatusLed(30);
    markStateChanged(needSave);
}

void updateCloudMqtt() {
    if (!lamp.cloudEnable || WiFi.status() != WL_CONNECTED) {
        if (mqtt.connected()) mqtt.disconnect();
        return;
    }

    const uint32_t now = millis();
    if (!mqtt.connected()) {
        if (now - lastMqttTryMs < 5000) return;
        lastMqttTryMs = now;

        String clientId = "ML3-" + channelId.substring(0, 12) + "-" + String(esp_random() & 0xFFF, HEX);
        if (mqtt.connect(clientId.c_str(), nullptr, nullptr,
                         topicState.c_str(), 0, true, "{\"online\":false}")) {
            mqtt.subscribe(topicCmd.c_str());
            mqttStateDirty = true;
            Serial.printf("[CLOUD] Зашифрованный канал активен для пользователя '%s'\n", profile.login);
        }
        return;
    }

    mqtt.loop();

    if (mqttStateDirty || (now - lastMqttPubMs >= 4000)) {
        mqttStateDirty = false;
        lastMqttPubMs = now;
        String js = buildStateJson();
        mqtt.publish(topicState.c_str(), js.c_str(), true);
    }
}

// ======================== СЕНСОР TTP223 ==================================
void updateTouchSensor() {
    const uint32_t now = millis();
    const bool raw = (digitalRead(PIN_TOUCH) == HIGH);

    if (raw != touchRawLast) { touchRawLast = raw; touchEdgeMs = now; }

    if ((now - touchEdgeMs) >= TOUCH_DEBOUNCE_MS && raw != touchStable) {
        touchStable = raw;
        if (touchStable) {
            touchPressMs = now; isHolding = false; dimAccumulator = lamp.brightness;
            totalTouches++; lastTouchEventMs = now;
            pulseStatusLed(40); mqttStateDirty = true;
        } else {
            touchReleaseMs = now;
            if (isHolding) { isHolding = false; dimDirection = -dimDirection; markStateChanged(true); }
            else clickCount++;
        }
    }

    if (touchStable) {
        if (!isHolding && (now - touchPressMs >= TOUCH_HOLD_START_MS)) {
            isHolding = true; clickCount = 0;
            if (!lamp.powerOn) { lamp.powerOn = true; dimAccumulator = 15.0f; dimDirection = 1; }
            lastHoldStepMs = now;
        }
        if (isHolding) {
            uint32_t dt = now - lastHoldStepMs; lastHoldStepMs = now;
            dimAccumulator += dimDirection * ((245.0f * dt) / (float)TOUCH_DIM_SWEEP_MS);
            if (dimAccumulator >= 255.0f) { dimAccumulator = 255.0f; dimDirection = -1; pulseStatusLed(25); }
            else if (dimAccumulator <= 8.0f) { dimAccumulator = 8.0f; dimDirection = 1; pulseStatusLed(25); }
            lamp.brightness = (uint8_t)dimAccumulator;
        }
    }

    if (!touchStable && clickCount > 0 && (now - touchReleaseMs >= TOUCH_MULTICLICK_MS)) {
        if (clickCount == 1) {
            lamp.powerOn = !lamp.powerOn;
        } else if (clickCount == 2) {
            lamp.powerOn = true;
            lamp.effect = (lamp.effect + 1) % FX_COUNT;
        } else if (clickCount == 3 || clickCount == 4) {
            lamp.powerOn = true;
            lamp.paletteIndex = (lamp.paletteIndex + 1) % PALETTE_COUNT;
            lamp.colorTop = MONSTER_PALETTE[lamp.paletteIndex];
            if (!lamp.splitColors) lamp.colorBottom = lamp.colorTop;
            if (lamp.effect != FX_STATIC && lamp.effect != FX_REACTOR && lamp.effect != FX_HEARTBEAT) lamp.effect = FX_STATIC;
        } else if (clickCount >= 5) {
            // 5 БЫСТРЫХ КАСАНИЙ: включает точку Monster-Lamp И разрешает физический сброс забытого пароля на 5 мин!
            enableSetupAp(300000UL);
            physicalResetUntilMs = now + 300000UL;
            effects.triggerBeacon({0, 210, 255}, 3);
        }
        clickCount = 0;
        pulseStatusLed(70);
        markStateChanged(true);
    }
}

// ======================== ДАТЧИКИ И ТАЙМЕРЫ ==============================
float updateSensorsAndTimers() {
    const uint32_t now = millis();
    if (ledBlinkOffMs != 0 && now >= ledBlinkOffMs) { digitalWrite(PIN_ONBOARD_LED, HIGH); ledBlinkOffMs = 0; }

    if (now - lastTempReadMs >= 3000) {
        lastTempReadMs = now;
        float t = temperatureRead();
        if (!isnan(t) && t > -20.0f && t < 120.0f) chipTempC = chipTempC * 0.8f + t * 0.2f;
    }

    if (lamp.batAdcEnable && (now - lastBatReadMs >= 1000)) {
        lastBatReadMs = now;
        float v = (analogReadMilliVolts(PIN_BAT_ADC) * 2.0f) / 1000.0f;
        batVoltage = (batVoltage < 0.5f) ? v : (batVoltage * 0.85f + v * 0.15f);
    }

    if (lamp.keepAliveEnable) {
        if (!keepAliveActive && (now - lastKeepAliveMs >= KEEPALIVE_PERIOD_MS)) {
            keepAliveActive = true; lastKeepAliveMs = now; digitalWrite(PIN_KEEP_ALIVE, HIGH);
        } else if (keepAliveActive && (now - lastKeepAliveMs >= KEEPALIVE_PULSE_MS)) {
            keepAliveActive = false; digitalWrite(PIN_KEEP_ALIVE, LOW);
        }
    } else if (keepAliveActive) {
        keepAliveActive = false; digitalWrite(PIN_KEEP_ALIVE, LOW);
    }

    if (lamp.powerOn && timerDurationMs > 0) {
        uint32_t elapsed = now - timerStartMs;
        if (elapsed >= timerDurationMs) {
            lamp.powerOn = false; lamp.timerMinutes = 0; timerDurationMs = 0;
            markStateChanged(true);
            return 0.0f;
        }
        uint32_t rem = timerDurationMs - elapsed;
        if (rem < 60000UL) return (float)rem / 60000.0f;
    }
    return 1.0f;
}

// ======================== HTTP МАРШРУТЫ С АВТОРИЗАЦИЕЙ ===================
void setupWebRoutes() {
    const char* headerKeys[] = {"X-Monster-Token"};
    server.collectHeaders(headerKeys, 1);

    server.on("/", HTTP_GET, []() { server.send_P(200, "text/html; charset=utf-8", MONSTER_INDEX_HTML); });
    server.on("/sticker-dog.png", HTTP_GET, []() {
        server.sendHeader("Cache-Control", "public, max-age=86400");
        server.send_P(200, "image/png", (const char*)STICKER_DOG_PNG, STICKER_DOG_PNG_LEN);
    });
    server.on("/manifest.json", HTTP_GET, []() { server.send_P(200, "application/manifest+json", MONSTER_MANIFEST_JSON); });
    server.on("/icon.svg", HTTP_GET, []() { server.send_P(200, "image/svg+xml", MONSTER_ICON_SVG); });
    server.onNotFound([]() {
        server.sendHeader("Location", "http://192.168.4.1/", true);
        server.send(302, "text/plain", "");
    });

    // Публичный пинг для экрана входа (сообщает, активирован ли физический сброс 5 касаниями)
    server.on("/api/auth/info", HTTP_GET, []() {
        bool phys = (physicalResetUntilMs > millis());
        bool isDefault = (authHash64 == computeAuthHash("monster", "monster123"));
        char buf[160];
        snprintf(buf, sizeof(buf), "{\"physReset\":%s,\"isDefault\":%s}",
                 phys ? "true" : "false", isDefault ? "true" : "false");
        server.send(200, "application/json", buf);
    });

    // Проверка логина/пароля (по производному токену)
    server.on("/api/auth/login", HTTP_POST, []() {
        if (!isHttpAuthorized()) {
            server.send(401, "application/json", "{\"ok\":false,\"err\":\"Неверный логин или пароль\"}");
            return;
        }
        server.send(200, "application/json", buildStateJson());
    });

    // Смена логина, пароля и профиля (по текущему токену ИЛИ по физическому сбросу 5 касаниями!)
    server.on("/api/auth/change", HTTP_POST, []() {
        bool phys = (physicalResetUntilMs > millis());
        if (!isHttpAuthorized() && !phys) {
            server.send(401, "application/json", "{\"ok\":false,\"err\":\"Неверный текущий пароль\"}");
            return;
        }
        String nl = server.arg("new_login");
        String nh = server.arg("new_hash");
        if (server.hasArg("pname")) applyKeyValParam("pname", server.arg("pname"));
        if (server.hasArg("pava"))  applyKeyValParam("pava",  server.arg("pava"));
        if (server.hasArg("pskin")) applyKeyValParam("pskin", server.arg("pskin"));

        if (nl.length() >= 2 && nh.length() == 64) {
            physicalResetUntilMs = 0;
            applyNewCredentials(nl, nh);
            effects.triggerBeacon({57, 255, 20}, 2);
        }
        server.send(200, "application/json", "{\"ok\":true}");
    });

    // Все остальные API требуют валидного токена сессии!
    server.on("/api/state", HTTP_GET, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        server.send(200, "application/json", buildStateJson());
    });

    server.on("/api/set", HTTP_ANY, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        int args = server.args();
        for (int i = 0; i < args; i++) {
            String k = server.argName(i);
            if (k != "tok") applyKeyValParam(k, server.arg(i));
        }
        markStateChanged(true);
        server.send(200, "application/json", buildStateJson());
    });

    server.on("/api/preset", HTTP_POST, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        if (server.hasArg("save")) applyKeyValParam("preset_save", server.arg("save"));
        if (server.hasArg("load")) applyKeyValParam("preset_load", server.arg("load"));
        markStateChanged(true);
        server.send(200, "application/json", buildStateJson());
    });

    server.on("/api/wifi/scan", HTTP_GET, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        apKeepAliveUntil = millis() + 300000UL;
        int st = WiFi.scanComplete();
        if (st == WIFI_SCAN_FAILED) { WiFi.scanNetworks(true); server.send(200, "application/json", "{\"scanning\":true}"); return; }
        if (st == WIFI_SCAN_RUNNING) { server.send(200, "application/json", "{\"scanning\":true}"); return; }

        String activeSsid = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : "";
        String out = "{\"scanning\":false,\"nets\":[";
        bool first = true;
        for (int i = 0; i < st; i++) {
            String s = WiFi.SSID(i);
            if (s.length() == 0 || s == AP_SSID) continue;
            bool dup = false;
            for (int j = 0; j < i; j++) if (WiFi.SSID(j) == s) { dup = true; break; }
            if (dup) continue;
            bool isSaved = false;
            for (uint8_t k = 0; k < MAX_WIFI_SLOTS; k++) if (s.equals(savedWifi[k].ssid)) { isSaved = true; break; }
            s.replace("\"", "\\\"");
            if (!first) out += ",";
            first = false;
            out += "{\"ssid\":\"" + s + "\",\"rssi\":" + String(WiFi.RSSI(i)) +
                   ",\"enc\":" + String(WiFi.encryptionType(i) != WIFI_AUTH_OPEN ? "true" : "false") +
                   ",\"saved\":" + String(isSaved ? "true" : "false") +
                   ",\"active\":" + String(s == activeSsid ? "true" : "false") + "}";
        }
        out += "]}";
        WiFi.scanDelete();
        server.send(200, "application/json", out);
    });

    server.on("/api/wifi/connect", HTTP_POST, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        String s = server.arg("ssid");
        String p = server.arg("pass");
        if (s.length() == 0) { server.send(400, "application/json", "{\"ok\":false}"); return; }
        if (p.length() == 0) {
            for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) if (s.equals(savedWifi[i].ssid)) { p = savedWifi[i].pass; break; }
        }
        upsertWifiProfile(s, p);
        pendingSsid = s; wifiTestState = WCONN_TRYING; wifiTryStartMs = millis();
        apKeepAliveUntil = millis() + 300000UL;
        server.send(200, "application/json", "{\"ok\":true}");
        delay(80);
        WiFi.disconnect(false);
        WiFi.begin(s.c_str(), p.c_str());
    });

    server.on("/api/wifi/status", HTTP_GET, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        const char* stStr = "idle";
        if (wifiTestState == WCONN_TRYING) stStr = "trying";
        else if (wifiTestState == WCONN_OK || WiFi.status() == WL_CONNECTED) stStr = "connected";
        else if (wifiTestState == WCONN_FAIL) stStr = "failed";
        String ip = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "";
        String ss = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : pendingSsid;
        char buf[220];
        snprintf(buf, sizeof(buf), "{\"state\":\"%s\",\"ssid\":\"%s\",\"ip\":\"%s\"}", stStr, ss.c_str(), ip.c_str());
        server.send(200, "application/json", buf);
    });

    server.on("/api/wifi/forget", HTTP_POST, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        if (server.hasArg("all")) {
            memset(savedWifi, 0, sizeof(savedWifi));
            saveWifiProfilesToNvs(); WiFi.disconnect(false); enableSetupAp(300000UL);
        } else if (server.hasArg("slot")) {
            uint8_t sl = constrain(server.arg("slot").toInt(), 0, MAX_WIFI_SLOTS - 1);
            String rem = savedWifi[sl].ssid;
            for (uint8_t i = sl; i < MAX_WIFI_SLOTS - 1; i++) savedWifi[i] = savedWifi[i + 1];
            memset(&savedWifi[MAX_WIFI_SLOTS - 1], 0, sizeof(WifiCredential));
            saveWifiProfilesToNvs();
            if (WiFi.status() == WL_CONNECTED && WiFi.SSID() == rem) { WiFi.disconnect(false); enableSetupAp(300000UL); }
        }
        markStateChanged(false);
        server.send(200, "application/json", "{\"ok\":true}");
    });

    server.on("/api/deepoff", HTTP_POST, []() {
        if (!isHttpAuthorized()) { server.send(401, "application/json", "{\"auth\":false}"); return; }
        server.send(200, "application/json", "{\"ok\":true}");
        delay(150);
        stripTop.clear(); stripBottom.clear(); stripTop.show(); stripBottom.show();
        digitalWrite(PIN_KEEP_ALIVE, LOW); digitalWrite(PIN_ONBOARD_LED, HIGH);
        esp_deep_sleep_enable_gpio_wakeup(1ULL << PIN_TOUCH, ESP_GPIO_WAKEUP_GPIO_HIGH);
        esp_deep_sleep_start();
    });

    server.on("/update", HTTP_POST, []() {
        if (!isHttpAuthorized()) { server.send(401, "text/plain", "UNAUTHORIZED"); return; }
        bool ok = !Update.hasError();
        server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");
        delay(400);
        if (ok) ESP.restart();
    }, []() {
        if (!isHttpAuthorized()) return;
        HTTPUpload& up = server.upload();
        if (up.status == UPLOAD_FILE_START) Update.begin(UPDATE_SIZE_UNKNOWN);
        else if (up.status == UPLOAD_FILE_WRITE) Update.write(up.buf, up.currentSize);
        else if (up.status == UPLOAD_FILE_END) Update.end(true);
    });

    server.begin();
}

// ======================== SETUP & LOOP ===================================
void setup() {
    Serial.begin(115200);
    pinMode(PIN_TOUCH, INPUT);
    pinMode(PIN_KEEP_ALIVE, OUTPUT); digitalWrite(PIN_KEEP_ALIVE, LOW);
    pinMode(PIN_ONBOARD_LED, OUTPUT); digitalWrite(PIN_ONBOARD_LED, HIGH);
    analogReadResolution(12);

    loadSettings();
    effects.begin();
    pulseStatusLed(120);

    WiFi.persistent(false);
    enableSetupAp(AP_AUTO_HIDE_MS);
    WiFi.setSleep(true);
    connectBestSavedWifi();

    if (MDNS.begin("monster")) MDNS.addService("http", "tcp", 80);
    ArduinoOTA.setHostname("monster-lamp");
    ArduinoOTA.begin();

    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.setBufferSize(1280);
    mqtt.setCallback(onMqttMessage);

    setupWebRoutes();
    Serial.printf("=== MONSTER LAMP v3.0 AUTH READY | Login: '%s' ===\n", profile.login);
}

void loop() {
    if (apActive) dnsServer.processNextRequest();
    server.handleClient();
    ArduinoOTA.handle();

    updateWifiManager();
    updateCloudMqtt();
    updateTouchSensor();

    const float timerFade = updateSensorsAndTimers();
    effects.update(lamp, timerFade);

    commitSettingsIfNeeded();
    delay(10);
}
