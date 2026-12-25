#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
#include <ArduinoOTA.h>
#include <PubSubClient.h>
#include <esp_sleep.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "effects.h"
#include "web_ui.h"

// ======================== ГЛОБАЛЬНЫЕ ОБЪЕКТЫ =============================
Adafruit_NeoPixel stripTop(LEDS_PER_RING, PIN_RING_TOP, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel stripBottom(LEDS_PER_RING, PIN_RING_BOTTOM, NEO_GRB + NEO_KHZ800);
MonsterEffects    effects(stripTop, stripBottom);

WebServer   server(80);
DNSServer   dnsServer;
WiFiClient  espWifiClient;
PubSubClient mqtt(espWifiClient);
Preferences prefs;

LampState      lamp;
LampPreset     presets[4] = {};
WifiCredential savedWifi[MAX_WIFI_SLOTS] = {};

// Wi-Fi AP & Cloud настройки
static const char* AP_SSID     = "Monster-Lamp";
static const char* AP_PASS     = "monster123";
static const char* MQTT_BROKER = "broker.emqx.io";
static constexpr uint16_t MQTT_PORT = 1883;

String deviceKey  = "";
String topicState = "";
String topicCmd   = "";

// Машина состояний Multi-Wi-Fi и точки доступа
enum WifiConnTestState : uint8_t { WCONN_IDLE = 0, WCONN_TRYING = 1, WCONN_OK = 2, WCONN_FAIL = 3 };
WifiConnTestState wifiTestState = WCONN_IDLE;
String   pendingSsid      = "";
uint32_t wifiTryStartMs   = 0;
bool     apActive         = false;
uint32_t apKeepAliveUntil = 0;   // До какого времени гарантированно держать точку Monster-Lamp
uint32_t staConnectedMs   = 0;
uint32_t staLostSinceMs   = 0;
uint32_t lastAutoReconnectMs = 0;

// MQTT и телеметрия
uint32_t lastMqttTryMs    = 0;
uint32_t lastMqttPubMs    = 0;
bool     mqttStateDirty   = false;
float    chipTempC        = 34.0f;
uint32_t lastTempReadMs   = 0;

// Сохранение NVS
bool     prefsDirty       = false;
uint32_t prefsChangedMs   = 0;

// Таймер сна
uint32_t timerStartMs     = 0;
uint32_t timerDurationMs  = 0;

// Сенсор TTP223
bool     touchRawLast     = false;
bool     touchStable      = false;
uint32_t touchEdgeMs      = 0;
uint32_t touchPressMs     = 0;
uint32_t touchReleaseMs   = 0;
uint8_t  clickCount       = 0;
bool     isHolding        = false;
int8_t   dimDirection     = 1;
float    dimAccumulator   = 170.0f;
uint32_t lastHoldStepMs   = 0;
uint32_t totalTouches     = 0;
uint32_t lastTouchEventMs = 0;

// Keep-Alive & LED
uint32_t lastKeepAliveMs  = 0;
bool     keepAliveActive  = false;
uint32_t ledBlinkOffMs    = 0;

// Батарея ADC
float    batVoltage       = 0.0f;
uint32_t lastBatReadMs    = 0;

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

void rgbToHexNoHash(RGBColor c, char* out7) {
    snprintf(out7, 7, "%02x%02x%02x", c.r, c.g, c.b);
}

void rgbToHex(RGBColor c, char* out8) {
    snprintf(out8, 8, "#%02x%02x%02x", c.r, c.g, c.b);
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

String generateDeviceKey() {
    uint64_t mac = ESP.getEfuseMac();
    uint32_t rnd = esp_random() & 0xFFFF;
    char buf[24];
    snprintf(buf, sizeof(buf), "ML%02X%02X%02X-%04X",
             (uint8_t)(mac >> 24), (uint8_t)(mac >> 32), (uint8_t)(mac >> 40), (unsigned)rnd);
    return String(buf);
}

void updateMqttTopics() {
    topicState = "monsterlamp/" + deviceKey + "/state";
    topicCmd   = "monsterlamp/" + deviceKey + "/cmd";
}

uint8_t countSavedWifi() {
    uint8_t c = 0;
    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
        if (savedWifi[i].ssid[0] != '\0') c++;
    }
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
        for (int i = shiftFrom; i > 0; i--) {
            savedWifi[i] = savedWifi[i - 1];
        }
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

    deviceKey = prefs.getString("dkey", "");
    if (deviceKey.length() < 6) {
        deviceKey = generateDeviceKey();
        prefs.putString("dkey", deviceKey);
    }
    updateMqttTopics();

    // Миграция старого поля ssid/pass + чтение 3 профилей
    String legacySsid = prefs.getString("ssid", "");
    String legacyPass = prefs.getString("pass", "");
    for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
        char ks[10], kp[10];
        snprintf(ks, sizeof(ks), "ws%u", i);
        snprintf(kp, sizeof(kp), "wp%u", i);
        String s = prefs.getString(ks, "");
        String p = prefs.getString(kp, "");
        strncpy(savedWifi[i].ssid, s.c_str(), 32);
        strncpy(savedWifi[i].pass, p.c_str(), 64);
    }
    if (savedWifi[0].ssid[0] == '\0' && legacySsid.length() > 0) {
        strncpy(savedWifi[0].ssid, legacySsid.c_str(), 32);
        strncpy(savedWifi[0].pass, legacyPass.c_str(), 64);
    }

    for (uint8_t i = 0; i < 4; i++) {
        char key[12];
        snprintf(key, sizeof(key), "pre%u", i);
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

// ======================== УПРАВЛЕНИЕ ТОЧКОЙ ДОСТУПА AP ===================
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
        Serial.printf("[WIFI] Точка доступа Monster-Lamp АКТИВНА (http://%s)\n",
                      WiFi.softAPIP().toString().c_str());
    }
}

void disableSetupAp() {
    if (apActive) {
        dnsServer.stop();
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        WiFi.setTxPower(WIFI_POWER_8_5dBm);
        apActive = false;
        Serial.println("[WIFI] Точка Monster-Lamp скрыта (активен домашний Wi-Fi)");
    }
}

// Автоподбор лучшей из 3 сохранённых Wi-Fi сетей
bool connectBestSavedWifi() {
    if (countSavedWifi() == 0) return false;
    Serial.println("[WIFI] Поиск знакомых сетей из памяти...");
    int n = WiFi.scanNetworks(false, false, false, 180);
    int bestSlot = -1;
    int bestRssi = -999;

    for (int i = 0; i < n; i++) {
        String s = WiFi.SSID(i);
        int rssi = WiFi.RSSI(i);
        for (uint8_t slot = 0; slot < MAX_WIFI_SLOTS; slot++) {
            if (savedWifi[slot].ssid[0] != '\0' && s.equals(savedWifi[slot].ssid)) {
                if (rssi > bestRssi) {
                    bestRssi = rssi;
                    bestSlot = slot;
                }
            }
        }
    }
    WiFi.scanDelete();

    if (bestSlot < 0) {
        // Если быстрый скан не поймал — пробуем слот 0 напрямую
        if (savedWifi[0].ssid[0] != '\0') bestSlot = 0;
        else return false;
    }

    Serial.printf("[WIFI] Подключение к сохранённой сети '%s'...\n", savedWifi[bestSlot].ssid);
    WiFi.begin(savedWifi[bestSlot].ssid, savedWifi[bestSlot].pass);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - t0 < 5500)) {
        delay(100);
    }
    if (WiFi.status() == WL_CONNECTED) {
        staConnectedMs = millis();
        Serial.printf("[WIFI] Подключено! IP: http://%s (http://monster.local)\n",
                      WiFi.localIP().toString().c_str());
        return true;
    }
    return false;
}

void updateWifiManager() {
    const uint32_t now = millis();
    const bool staOk = (WiFi.status() == WL_CONNECTED);

    // Проверка интерактивного подключения из Мастера Wi-Fi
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

    // Авто-скрытие точки Monster-Lamp через 3 мин стабильного домашнего Wi-Fi
    if (staOk) {
        staLostSinceMs = 0;
        if (apActive && lamp.autoHideAp && now > apKeepAliveUntil && WiFi.softAPgetStationNum() == 0) {
            disableSetupAp();
        }
    } else {
        // Если домашний Wi-Fi пропал — через 25 сек автоматически возвращаем точку Monster-Lamp!
        if (staLostSinceMs == 0) staLostSinceMs = now;
        if (!apActive && (now - staLostSinceMs >= STA_LOST_FALLBACK_MS)) {
            enableSetupAp(300000UL);
        }
        // Периодическая попытка тихого переподключения к знакомым сетям раз в 40 сек (если никто не сидит в AP)
        if (wifiTestState != WCONN_TRYING && countSavedWifi() > 0 &&
            (!apActive || WiFi.softAPgetStationNum() == 0) &&
            (now - lastAutoReconnectMs >= 40000UL)) {
            lastAutoReconnectMs = now;
            WiFi.reconnect();
        }
    }
}

// ======================== ОБЩАЯ ФУНКЦИЯ ПРИМЕНЕНИЯ КОМАНД ================
// Единый парсер и для локального HTTP /api/set, и для облачного пульта GitHub Pages (MQTT)!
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
    else if (k == "pix") {
        // Формат "индекс:rrggbb"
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

// ======================== СБОРКА JSON СОСТОЯНИЯ И ТЕЛЕМЕТРИИ =============
String buildStateJson() {
    char topHex[8], botHex[8], pTopHex[8], pBotHex[8];
    rgbToHex(lamp.colorTop, topHex);
    rgbToHex(lamp.colorBottom, botHex);
    rgbToHex(effects.previewTop(), pTopHex);
    rgbToHex(effects.previewBottom(), pBotHex);

    char pixStr[TOTAL_LEDS * 7 + 2];
    int pos = 0;
    for (uint8_t i = 0; i < TOTAL_LEDS; i++) {
        char h[7];
        rgbToHexNoHash(lamp.studioLeds[i], h);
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

    uint8_t batPct = 0;
    if (batVoltage >= 4.16f) batPct = 100;
    else if (batVoltage > 3.10f) batPct = (uint8_t)constrain((batVoltage - 3.10f) * 94.0f, 0.0f, 100.0f);

    char buf[960];
    snprintf(buf, sizeof(buf),
        "{\"online\":true,\"key\":\"%s\",\"on\":%s,\"fx\":%u,\"bri\":%u,\"spd\":%u,"
        "\"top\":\"%s\",\"bot\":\"%s\",\"pTop\":\"%s\",\"pBot\":\"%s\","
        "\"split\":%s,\"tmr\":%u,\"tmrRem\":%lu,"
        "\"maxMa\":%u,\"ledMa\":%u,\"ka\":%s,\"led\":%s,\"adc\":%s,"
        "\"autoAp\":%s,\"cloud\":%s,\"mqttOk\":%s,"
        "\"batV\":%.2f,\"batPct\":%u,\"tempC\":%.1f,\"rssi\":%d,"
        "\"uptime\":%lu,\"touches\":%lu,\"lastTouchAgo\":%lu,"
        "\"apOn\":%s,\"staOk\":%s,\"staSsid\":\"%s\",\"staIp\":\"%s\","
        "\"savedCount\":%u,\"savedNets\":[\"%s\",\"%s\",\"%s\"],"
        "\"presets\":[%u,%u,%u,%u],\"pix\":\"%s\"}",
        deviceKey.c_str(),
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
        staSsid.c_str(), staIp.c_str(),
        countSavedWifi(),
        savedWifi[0].ssid, savedWifi[1].ssid, savedWifi[2].ssid,
        presets[0].valid ? 1 : 0, presets[1].valid ? 1 : 0, presets[2].valid ? 1 : 0, presets[3].valid ? 1 : 0,
        pixStr
    );
    return String(buf);
}

// ======================== MQTT ОБЛАЧНАЯ СИНХРОНИЗАЦИЯ ====================
void onMqttMessage(char* topic, byte* payload, unsigned int length) {
    (void)topic;
    String msg;
    msg.reserve(length + 1);
    for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

    // Разбираем query-строку вида "on=1&fx=3&bri=200"
    int start = 0;
    bool needSave = false;
    while (start < (int)msg.length()) {
        int amp = msg.indexOf('&', start);
        if (amp < 0) amp = msg.length();
        String pair = msg.substring(start, amp);
        int eq = pair.indexOf('=');
        if (eq > 0) {
            String k = pair.substring(0, eq);
            String v = pair.substring(eq + 1);
            if (k != "ping") {
                applyKeyValParam(k, v);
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
        if (now - lastMqttTryMs < 6000) return;
        lastMqttTryMs = now;

        String clientId = "MonsterESP32-" + deviceKey;
        // LWT: если у банки пропало питание, сайт на GitHub Pages мгновенно увидит offline!
        if (mqtt.connect(clientId.c_str(), nullptr, nullptr,
                         topicState.c_str(), 0, true, "{\"online\":false}")) {
            mqtt.subscribe(topicCmd.c_str());
            mqttStateDirty = true;
            Serial.printf("[CLOUD] MQTT подключён! Ключ для сайта GitHub: %s\n", deviceKey.c_str());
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

// ======================== СЕНСОР TTP223 (+ 5 КАСАНИЙ = WI-FI SETUP!) =====
void updateTouchSensor() {
    const uint32_t now = millis();
    const bool raw = (digitalRead(PIN_TOUCH) == HIGH);

    if (raw != touchRawLast) {
        touchRawLast = raw;
        touchEdgeMs = now;
    }

    if ((now - touchEdgeMs) >= TOUCH_DEBOUNCE_MS && raw != touchStable) {
        touchStable = raw;
        if (touchStable) {
            touchPressMs = now;
            isHolding = false;
            dimAccumulator = lamp.brightness;
            totalTouches++;
            lastTouchEventMs = now;
            pulseStatusLed(40);
            mqttStateDirty = true;
        } else {
            touchReleaseMs = now;
            if (isHolding) {
                isHolding = false;
                dimDirection = -dimDirection;
                markStateChanged(true);
            } else {
                clickCount++;
            }
        }
    }

    if (touchStable) {
        if (!isHolding && (now - touchPressMs >= TOUCH_HOLD_START_MS)) {
            isHolding = true;
            clickCount = 0;
            if (!lamp.powerOn) {
                lamp.powerOn = true;
                dimAccumulator = 15.0f;
                dimDirection = 1;
            }
            lastHoldStepMs = now;
        }
        if (isHolding) {
            uint32_t dt = now - lastHoldStepMs;
            lastHoldStepMs = now;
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
            if (lamp.effect != FX_STATIC && lamp.effect != FX_REACTOR && lamp.effect != FX_HEARTBEAT) {
                lamp.effect = FX_STATIC;
            }
        } else if (clickCount >= 5) {
            // 5 БЫСТРЫХ КАСАНИЙ — принудительный режим настройки/смены Wi-Fi сети!
            enableSetupAp(300000UL);
            effects.triggerBeacon({0, 210, 255}, 3);
            Serial.println("[TOUCH] 5 касаний -> Активирован режим настройки Wi-Fi (Monster-Lamp)!");
        }
        clickCount = 0;
        pulseStatusLed(70);
        markStateChanged(true);
    }
}

// ======================== ДАТЧИКИ И ТАЙМЕРЫ ==============================
float updateSensorsAndTimers() {
    const uint32_t now = millis();

    if (ledBlinkOffMs != 0 && now >= ledBlinkOffMs) {
        digitalWrite(PIN_ONBOARD_LED, HIGH);
        ledBlinkOffMs = 0;
    }

    // Встроенный аппаратный термодатчик кристалла ESP32-C3
    if (now - lastTempReadMs >= 3000) {
        lastTempReadMs = now;
        float t = temperatureRead();
        if (!isnan(t) && t > -20.0f && t < 120.0f) {
            chipTempC = chipTempC * 0.8f + t * 0.2f;
        }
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

// ======================== ВЕБ-СЕРВЕР И МАСТЕР WI-FI ======================
void setupWebRoutes() {
    server.on("/", HTTP_GET, []() {
        server.send_P(200, "text/html; charset=utf-8", MONSTER_INDEX_HTML);
    });
    server.on("/manifest.json", HTTP_GET, []() {
        server.send_P(200, "application/manifest+json", MONSTER_MANIFEST_JSON);
    });
    server.on("/icon.svg", HTTP_GET, []() {
        server.send_P(200, "image/svg+xml", MONSTER_ICON_SVG);
    });
    server.onNotFound([]() {
        server.sendHeader("Location", "http://192.168.4.1/", true);
        server.send(302, "text/plain", "");
    });

    server.on("/api/state", HTTP_GET, []() {
        server.send(200, "application/json", buildStateJson());
    });

    server.on("/api/set", HTTP_ANY, []() {
        int args = server.args();
        for (int i = 0; i < args; i++) {
            applyKeyValParam(server.argName(i), server.arg(i));
        }
        markStateChanged(true);
        server.send(200, "application/json", buildStateJson());
    });

    server.on("/api/preset", HTTP_POST, []() {
        if (server.hasArg("save")) applyKeyValParam("preset_save", server.arg("save"));
        if (server.hasArg("load")) applyKeyValParam("preset_load", server.arg("load"));
        markStateChanged(true);
        server.send(200, "application/json", buildStateJson());
    });

    // Асинхронный Wi-Fi сканер без остановки анимации колец!
    server.on("/api/wifi/scan", HTTP_GET, []() {
        apKeepAliveUntil = millis() + 300000UL; // Продлеваем работу AP, пока пользователь в мастере
        int st = WiFi.scanComplete();
        if (st == WIFI_SCAN_FAILED) {
            WiFi.scanNetworks(true);
            server.send(200, "application/json", "{\"scanning\":true}");
            return;
        }
        if (st == WIFI_SCAN_RUNNING) {
            server.send(200, "application/json", "{\"scanning\":true}");
            return;
        }

        String activeSsid = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : "";
        String out = "{\"scanning\":false,\"nets\":[";
        bool first = true;
        for (int i = 0; i < st; i++) {
            String s = WiFi.SSID(i);
            if (s.length() == 0 || s == AP_SSID) continue;
            // Пропускаем дубликаты репитеров с тем же SSID
            bool dup = false;
            for (int j = 0; j < i; j++) {
                if (WiFi.SSID(j) == s) { dup = true; break; }
            }
            if (dup) continue;

            bool isSaved = false;
            for (uint8_t k = 0; k < MAX_WIFI_SLOTS; k++) {
                if (s.equals(savedWifi[k].ssid)) { isSaved = true; break; }
            }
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

    // Бесшовное подключение к новой Wi-Fi сети без перезагрузки ESP32
    server.on("/api/wifi/connect", HTTP_POST, []() {
        String s = server.arg("ssid");
        String p = server.arg("pass");
        if (s.length() == 0) {
            server.send(400, "application/json", "{\"ok\":false}");
            return;
        }
        // Если пароль пустой, но сеть уже была в памяти — берём сохранённый пароль
        if (p.length() == 0) {
            for (uint8_t i = 0; i < MAX_WIFI_SLOTS; i++) {
                if (s.equals(savedWifi[i].ssid)) { p = savedWifi[i].pass; break; }
            }
        }
        upsertWifiProfile(s, p);
        pendingSsid = s;
        wifiTestState = WCONN_TRYING;
        wifiTryStartMs = millis();
        apKeepAliveUntil = millis() + 300000UL;

        server.send(200, "application/json", "{\"ok\":true}");
        delay(80);
        WiFi.disconnect(false);
        WiFi.begin(s.c_str(), p.c_str());
    });

    server.on("/api/wifi/status", HTTP_GET, []() {
        const char* stStr = "idle";
        if (wifiTestState == WCONN_TRYING) stStr = "trying";
        else if (wifiTestState == WCONN_OK || WiFi.status() == WL_CONNECTED) stStr = "connected";
        else if (wifiTestState == WCONN_FAIL) stStr = "failed";

        String ip = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "";
        String ss = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : pendingSsid;
        char buf[240];
        snprintf(buf, sizeof(buf),
                 "{\"state\":\"%s\",\"ssid\":\"%s\",\"ip\":\"%s\",\"key\":\"%s\"}",
                 stStr, ss.c_str(), ip.c_str(), deviceKey.c_str());
        server.send(200, "application/json", buf);
    });

    server.on("/api/wifi/forget", HTTP_POST, []() {
        if (server.hasArg("all")) {
            memset(savedWifi, 0, sizeof(savedWifi));
            saveWifiProfilesToNvs();
            WiFi.disconnect(false);
            enableSetupAp(300000UL);
        } else if (server.hasArg("slot")) {
            uint8_t sl = constrain(server.arg("slot").toInt(), 0, MAX_WIFI_SLOTS - 1);
            String removedSsid = savedWifi[sl].ssid;
            for (uint8_t i = sl; i < MAX_WIFI_SLOTS - 1; i++) savedWifi[i] = savedWifi[i + 1];
            memset(&savedWifi[MAX_WIFI_SLOTS - 1], 0, sizeof(WifiCredential));
            saveWifiProfilesToNvs();
            if (WiFi.status() == WL_CONNECTED && WiFi.SSID() == removedSsid) {
                WiFi.disconnect(false);
                enableSetupAp(300000UL);
            }
        }
        markStateChanged(false);
        server.send(200, "application/json", "{\"ok\":true}");
    });

    server.on("/api/deepoff", HTTP_POST, []() {
        server.send(200, "application/json", "{\"ok\":true}");
        delay(150);
        stripTop.clear(); stripBottom.clear();
        stripTop.show();  stripBottom.show();
        digitalWrite(PIN_KEEP_ALIVE, LOW);
        digitalWrite(PIN_ONBOARD_LED, HIGH);
        esp_deep_sleep_enable_gpio_wakeup(1ULL << PIN_TOUCH, ESP_GPIO_WAKEUP_GPIO_HIGH);
        esp_deep_sleep_start();
    });

    server.on("/update", HTTP_POST, []() {
        bool ok = !Update.hasError();
        server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");
        delay(400);
        if (ok) ESP.restart();
    }, []() {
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
    pinMode(PIN_KEEP_ALIVE, OUTPUT);
    digitalWrite(PIN_KEEP_ALIVE, LOW);
    pinMode(PIN_ONBOARD_LED, OUTPUT);
    digitalWrite(PIN_ONBOARD_LED, HIGH);
    analogReadResolution(12);

    loadSettings();
    effects.begin();
    pulseStatusLed(120);

    WiFi.persistent(false);
    enableSetupAp(AP_AUTO_HIDE_MS);
    WiFi.setSleep(true);

    connectBestSavedWifi();

    if (MDNS.begin("monster")) {
        MDNS.addService("http", "tcp", 80);
    }
    ArduinoOTA.setHostname("monster-lamp");
    ArduinoOTA.begin();

    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.setBufferSize(1024);
    mqtt.setCallback(onMqttMessage);

    setupWebRoutes();
    Serial.printf("=== MONSTER LAMP v2.0 READY | Cloud Key: %s ===\n", deviceKey.c_str());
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
