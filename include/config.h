#pragma once
#include <Arduino.h>

// ======================== РАСПИНОВКА MONSTER LAMP ========================
static constexpr uint8_t PIN_RING_TOP     = 4;   // GPIO4 -> Кольцо №1 (Верх логотипа, 8 LED)
static constexpr uint8_t PIN_RING_BOTTOM  = 5;   // GPIO5 -> Кольцо №2 (Низ логотипа, 8 LED)
static constexpr uint8_t PIN_TOUCH        = 3;   // GPIO3 -> Сенсор TTP223 (I/O, RTC Wakeup)
static constexpr uint8_t PIN_KEEP_ALIVE   = 6;   // GPIO6 -> Импульс Keep-Alive для IP5306
static constexpr uint8_t PIN_BAT_ADC      = 1;   // GPIO1 -> Опциональный делитель 100к/100к АКБ
static constexpr uint8_t PIN_ONBOARD_LED  = 8;   // GPIO8 -> Встроенный синий LED (Active LOW)

static constexpr uint8_t LEDS_PER_RING    = 8;
static constexpr uint8_t TOTAL_LEDS       = 16;
static constexpr uint8_t MAX_WIFI_SLOTS   = 3;   // Память на 3 Wi-Fi сети (дом, телефон, гости)

// ======================== ПАРАМЕТРЫ ПИТАНИЯ И СЕНСОРА ====================
static constexpr uint16_t DEFAULT_MAX_MA  = 500;
static constexpr uint16_t MIN_MAX_MA      = 150;
static constexpr uint16_t MAX_MAX_MA      = 900;

static constexpr uint32_t TOUCH_DEBOUNCE_MS   = 25;
static constexpr uint32_t TOUCH_MULTICLICK_MS = 350;
static constexpr uint32_t TOUCH_HOLD_START_MS = 430;
static constexpr uint32_t TOUCH_DIM_SWEEP_MS  = 2400;

static constexpr uint32_t KEEPALIVE_PERIOD_MS = 15000;
static constexpr uint32_t KEEPALIVE_PULSE_MS  = 120;

// Авто-скрытие точки доступа Monster-Lamp через 3 минуты после подключения к роутеру
static constexpr uint32_t AP_AUTO_HIDE_MS     = 180000UL;
// Авто-поднятие точки доступа, если роутер пропал на 25 секунд
static constexpr uint32_t STA_LOST_FALLBACK_MS = 25000UL;

// ======================== СПИСОК 10 ЭФФЕКТОВ =============================
enum EffectId : uint8_t {
    FX_STATIC    = 0,
    FX_TOXIC     = 1,
    FX_REACTOR   = 2,
    FX_LIGHTNING = 3,
    FX_FIRE      = 4,
    FX_SPECTRUM  = 5,
    FX_HEARTBEAT = 6,
    FX_SLEEP     = 7,
    FX_AURORA    = 8,
    FX_STUDIO    = 9, // По-диодная раскраска всех 16 светодиодов (Pixel Studio)
    FX_COUNT     = 10
};

struct RGBColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

static constexpr RGBColor MONSTER_PALETTE[] = {
    { 57, 255,  20}, // 0: Monster Original Toxic Green (#39FF14)
    {  0, 255, 140}, // 1: Monster Nitro Cyber Mint
    {170,   0, 255}, // 2: Monster Ultra Violet
    {255,  20, 110}, // 3: Monster Pipeline Punch
    {255, 130,   0}, // 4: Monster Mango Loco
    {  0, 195, 255}, // 5: Monster Zero Blue
    {255,  85,   0}, // 6: Warm Amber Night
    {255,   0,  30}  // 7: Monster Assault Red
};
static constexpr uint8_t PALETTE_COUNT = sizeof(MONSTER_PALETTE) / sizeof(MONSTER_PALETTE[0]);

struct WifiCredential {
    char ssid[33];
    char pass[65];
};

struct LampPreset {
    bool     valid;
    uint8_t  effect;
    uint8_t  brightness;
    uint8_t  speed;
    RGBColor colorTop;
    RGBColor colorBottom;
    bool     splitColors;
};

struct LampState {
    bool     powerOn         = true;
    uint8_t  effect          = FX_TOXIC;
    uint8_t  brightness      = 170;
    uint8_t  speed           = 128;
    RGBColor colorTop        = {57, 255, 20};
    RGBColor colorBottom     = {20, 200,  0};
    bool     splitColors     = false;
    uint16_t maxCurrentMa    = DEFAULT_MAX_MA;
    uint16_t timerMinutes    = 0;
    bool     keepAliveEnable = true;
    bool     statusLedEnable = true;
    bool     batAdcEnable    = false;
    bool     autoHideAp      = true;         // Прятать точку Monster-Lamp, когда есть домашний Wi-Fi
    bool     cloudEnable     = true;         // Удалённый мониторинг/управление для GitHub Pages сайта
    uint8_t  paletteIndex    = 0;
    RGBColor studioLeds[TOTAL_LEDS] = {      // 0..7 Верхнее кольцо, 8..15 Нижнее кольцо
        {57,255,20},{57,255,20},{0,255,140},{0,255,140},{57,255,20},{57,255,20},{0,255,140},{0,255,140},
        {20,180,0},{20,180,0},{57,255,20},{57,255,20},{20,180,0},{20,180,0},{57,255,20},{57,255,20}
    };
};
