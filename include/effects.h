#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

class MonsterEffects {
public:
    MonsterEffects(Adafruit_NeoPixel& top, Adafruit_NeoPixel& bottom)
        : _top(top), _bottom(bottom) {}

    void begin() {
        _top.begin();
        _bottom.begin();
        _top.clear();
        _bottom.clear();
        _top.show();
        _bottom.show();
    }

    // Короткая системная вспышка-индикатор (напр. 3 голубые вспышки при включении режима настройки Wi-Fi!)
    void triggerBeacon(RGBColor color, uint8_t flashes = 3) {
        _beaconColor = color;
        _beaconFlashesLeft = flashes * 2;
        _beaconStepMs = millis();
    }

    void update(const LampState& st, float fadeMultiplier) {
        const uint32_t now = millis();
        const uint32_t dt = (now >= _lastMs) ? (now - _lastMs) : 11;
        _lastMs = now;

        // Системный световой маяк (напр. активация точки доступа Wi-Fi 5 касаниями)
        if (_beaconFlashesLeft > 0) {
            if (now - _beaconStepMs >= 130) {
                _beaconStepMs = now;
                _beaconFlashesLeft--;
            }
            bool lit = (_beaconFlashesLeft % 2 == 1);
            RGBColor c = lit ? _beaconColor : RGBColor{0, 0, 0};
            for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
                _bufTop[i] = c;
                _bufBot[i] = c;
            }
            pushToStrips(190, st.maxCurrentMa);
            return;
        }

        const float targetMaster = st.powerOn ? fadeMultiplier : 0.0f;
        const float step = dt * 0.0035f;
        if (_masterFade < targetMaster) {
            _masterFade = min(targetMaster, _masterFade + step);
        } else if (_masterFade > targetMaster) {
            _masterFade = max(targetMaster, _masterFade - step);
        }

        if (_masterFade <= 0.002f) {
            memset(_bufTop, 0, sizeof(_bufTop));
            memset(_bufBot, 0, sizeof(_bufBot));
            _currentMa = 16;
            pushToStrips(0);
            return;
        }

        _phase += (uint32_t)(dt * (18 + (uint32_t)st.speed * 2));

        switch (st.effect) {
            case FX_STATIC:    renderStatic(st); break;
            case FX_TOXIC:     renderToxic(); break;
            case FX_REACTOR:   renderReactor(st); break;
            case FX_LIGHTNING: renderLightning(now, st.speed); break;
            case FX_FIRE:      renderFire(dt, st.speed); break;
            case FX_SPECTRUM:  renderSpectrum(); break;
            case FX_HEARTBEAT: renderHeartbeat(now, st); break;
            case FX_SLEEP:     renderSleep(); break;
            case FX_AURORA:    renderAurora(); break;
            case FX_STUDIO:    renderStudio(st); break;
            default:           renderToxic(); break;
        }

        const uint8_t effBri = (uint8_t)(st.brightness * _masterFade);
        pushToStrips(effBri, st.maxCurrentMa);
    }

    uint16_t estimatedLedCurrentMa() const { return _currentMa; }
    RGBColor previewTop() const { return _bufTop[0]; }
    RGBColor previewBottom() const { return _bufBot[0]; }

private:
    Adafruit_NeoPixel& _top;
    Adafruit_NeoPixel& _bottom;

    RGBColor _bufTop[LEDS_PER_RING] = {};
    RGBColor _bufBot[LEDS_PER_RING] = {};

    uint32_t _lastMs     = 0;
    uint32_t _phase      = 0;
    float    _masterFade = 0.0f;
    uint16_t _currentMa  = 0;

    RGBColor _beaconColor       = {0, 195, 255};
    uint8_t  _beaconFlashesLeft = 0;
    uint32_t _beaconStepMs      = 0;

    uint32_t _nextBoltMs = 0;
    uint8_t  _boltStage  = 0;
    uint8_t  _heatBot[LEDS_PER_RING] = {};
    uint8_t  _heatTop[LEDS_PER_RING] = {};
    uint32_t _fireAccMs  = 0;

    static uint8_t gamma8(uint8_t x) {
        const uint16_t v = (uint16_t)x * (uint16_t)x;
        return (uint8_t)((v * (uint32_t)x + 32512UL) / 65025UL);
    }

    static uint8_t sin8_fast(uint8_t theta) {
        float rad = theta * (2.0f * PI / 256.0f);
        return (uint8_t)(127.5f + 127.5f * sinf(rad));
    }

    static RGBColor hsvToRgb(uint8_t h, uint8_t s, uint8_t v) {
        if (s == 0) return {v, v, v};
        uint8_t region = h / 43;
        uint8_t remainder = (h - (region * 43)) * 6;
        uint8_t p = (v * (255 - s)) >> 8;
        uint8_t q = (v * (255 - ((s * remainder) >> 8))) >> 8;
        uint8_t t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;
        switch (region) {
            case 0:  return {v, t, p};
            case 1:  return {q, v, p};
            case 2:  return {p, v, t};
            case 3:  return {p, q, v};
            case 4:  return {t, p, v};
            default: return {v, p, q};
        }
    }

    static RGBColor blendRgb(RGBColor a, RGBColor b, uint8_t amountOfB) {
        uint16_t inv = 255 - amountOfB;
        return {
            (uint8_t)((a.r * inv + b.r * amountOfB) / 255),
            (uint8_t)((a.g * inv + b.g * amountOfB) / 255),
            (uint8_t)((a.b * inv + b.b * amountOfB) / 255)
        };
    }

    static void fadeBuf(RGBColor* buf, uint8_t decay) {
        uint16_t keep = 255 - decay;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            buf[i].r = (uint8_t)((buf[i].r * keep) >> 8);
            buf[i].g = (uint8_t)((buf[i].g * keep) >> 8);
            buf[i].b = (uint8_t)((buf[i].b * keep) >> 8);
        }
    }

    void renderStatic(const LampState& st) {
        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufTop[i] = cTop;
            _bufBot[i] = cBot;
        }
    }

    void renderToxic() {
        uint8_t baseAngle = (uint8_t)(_phase >> 9);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t wBot = sin8_fast(baseAngle + i * 10);
            uint8_t wTop = sin8_fast(baseAngle - 38 + i * 10);
            _bufBot[i] = blendRgb({4, 48, 0}, {65, 255, 18}, wBot);
            _bufTop[i] = blendRgb({4, 48, 0}, {75, 255, 24}, wTop);
        }
    }

    void renderReactor(const LampState& st) {
        fadeBuf(_bufTop, 28);
        fadeBuf(_bufBot, 28);
        uint8_t vertWave = sin8_fast((uint8_t)(_phase >> 9));
        uint8_t rotIdx = (uint8_t)((_phase >> 10) % LEDS_PER_RING);
        uint8_t nextIdx = (rotIdx + 1) % LEDS_PER_RING;

        RGBColor core = st.colorTop;
        RGBColor hot  = blendRgb(core, {200, 255, 180}, 120);
        uint8_t topGain = vertWave;
        uint8_t botGain = 255 - vertWave;

        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            bool isHead = (i == rotIdx || i == nextIdx);
            RGBColor src = isHead ? hot : core;
            uint8_t kT = isHead ? topGain : (topGain >> 1);
            uint8_t kB = isHead ? botGain : (botGain >> 1);
            _bufTop[i] = blendRgb(_bufTop[i], src, kT >> 1);
            _bufBot[i] = blendRgb(_bufBot[i], src, kB >> 1);
        }
    }

    void renderLightning(uint32_t now, uint8_t speed) {
        fadeBuf(_bufTop, 36);
        fadeBuf(_bufBot, 36);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            if (_bufTop[i].g < 14) _bufTop[i].g = 14;
            if (_bufBot[i].g < 14) _bufBot[i].g = 14;
        }
        if (now >= _nextBoltMs) {
            if (_boltStage == 0) {
                uint8_t pos = random(0, LEDS_PER_RING);
                for (uint8_t k = 0; k < 4; k++) {
                    _bufTop[(pos + k) % LEDS_PER_RING] = {200, 255, 220};
                }
                _boltStage = 1;
                _nextBoltMs = now + random(35, 85);
            } else if (_boltStage == 1) {
                for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
                    _bufBot[i] = (random(0, 10) > 3) ? RGBColor{160, 255, 190} : RGBColor{30, 180, 60};
                }
                _boltStage = (random(0, 10) > 4) ? 2 : 0;
                _nextBoltMs = now + (_boltStage == 2 ? 55 : random(400, 2200 - speed * 6));
            } else {
                for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
                    _bufTop[i] = {230, 255, 240};
                    _bufBot[i] = {120, 255, 140};
                }
                _boltStage = 0;
                uint32_t maxGap = (speed > 220) ? 600 : (2400 - (uint32_t)speed * 8);
                _nextBoltMs = now + random(280, max((uint32_t)350, maxGap));
            }
        }
    }

    static RGBColor heatToColor(uint8_t temperature) {
        uint8_t t192 = (uint8_t)(((uint16_t)temperature * 191) / 255);
        uint8_t heatramp = (t192 & 0x3F) << 2;
        if (t192 > 0x80) return {255, 255, (uint8_t)(heatramp >> 1)};
        if (t192 > 0x40) return {255, (uint8_t)((heatramp * 190) >> 8), 0};
        return {heatramp, 0, 0};
    }

    void renderFire(uint32_t dt, uint8_t speed) {
        _fireAccMs += dt;
        uint32_t stepMs = 45 - ((uint32_t)speed * 30 / 255);
        if (_fireAccMs < stepMs) return;
        _fireAccMs = 0;

        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t coolB = random(4, 18);
            _heatBot[i] = (_heatBot[i] > coolB) ? (_heatBot[i] - coolB) : 0;
            uint8_t prev = (i + LEDS_PER_RING - 1) % LEDS_PER_RING;
            uint8_t next = (i + 1) % LEDS_PER_RING;
            uint16_t rising = ((uint16_t)_heatBot[i] * 2 + _heatBot[prev] + _heatBot[next]) / 4;
            uint8_t coolT = random(18, 42);
            _heatTop[i] = (rising > coolT) ? (uint8_t)(rising - coolT) : 0;
            if (random(0, 255) < 120) {
                uint16_t sparked = (uint16_t)_heatBot[i] + random(90, 175);
                _heatBot[i] = (sparked > 255) ? 255 : (uint8_t)sparked;
            }
            _bufBot[i] = heatToColor(max((uint8_t)70, _heatBot[i]));
            _bufTop[i] = heatToColor(_heatTop[i]);
        }
    }

    void renderSpectrum() {
        uint8_t baseHue = (uint8_t)(_phase >> 10);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufBot[i] = hsvToRgb(baseHue + i * 16, 245, 255);
            _bufTop[i] = hsvToRgb(baseHue + 36 + i * 16, 245, 255);
        }
    }

    void renderHeartbeat(uint32_t now, const LampState& st) {
        uint32_t period = 1650 - ((uint32_t)st.speed * 4);
        if (period < 650) period = 650;
        auto pulseEnvelope = [period](uint32_t t) -> uint8_t {
            uint32_t p = t % period;
            if (p < 110) return (uint8_t)(40 + (215UL * sinf(PI * p / 110.0f)));
            if (p >= 190 && p < 310) return (uint8_t)(40 + (170UL * sinf(PI * (p - 190) / 120.0f)));
            return 28;
        };
        uint8_t ampBot = pulseEnvelope(now);
        uint8_t ampTop = pulseEnvelope((now > 85) ? (now - 85) : 0);
        RGBColor base = st.colorTop;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufBot[i] = {(uint8_t)((base.r * ampBot) >> 8), (uint8_t)((base.g * ampBot) >> 8), (uint8_t)((base.b * ampBot) >> 8)};
            _bufTop[i] = {(uint8_t)((base.r * ampTop) >> 8), (uint8_t)((base.g * ampTop) >> 8), (uint8_t)((base.b * ampTop) >> 8)};
        }
    }

    void renderSleep() {
        uint8_t slowWave = sin8_fast((uint8_t)(_phase >> 11));
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t local = sin8_fast((uint8_t)((_phase >> 11) + i * 24));
            _bufBot[i] = {255, (uint8_t)(82 + (local >> 4)), 0};
            _bufTop[i] = {230, (uint8_t)(72 + (slowWave >> 4)), 0};
        }
    }

    void renderAurora() {
        uint8_t t1 = (uint8_t)(_phase >> 10);
        uint8_t t2 = (uint8_t)(_phase >> 11);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t w1 = sin8_fast(t1 + i * 32);
            uint8_t w2 = sin8_fast(t2 * 3 - i * 28);
            uint8_t mix = (uint8_t)(((uint16_t)w1 + w2) >> 1);
            _bufBot[i] = hsvToRgb(88 + ((uint16_t)mix * 85 >> 8), 240, 155 + (w2 >> 1));
            _bufTop[i] = hsvToRgb(96 + ((uint16_t)w2 * 105 >> 8), 235, 140 + (w1 >> 1));
        }
    }

    // 10. PIXEL STUDIO: По-диодная раскраска всех 16 точек (с опциональным плавным вращением при speed > 20)
    void renderStudio(const LampState& st) {
        uint8_t shift = (st.speed > 20) ? (uint8_t)((_phase >> 11) % LEDS_PER_RING) : 0;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufTop[i] = st.studioLeds[(i + shift) % LEDS_PER_RING];
            _bufBot[i] = st.studioLeds[LEDS_PER_RING + ((i + shift) % LEDS_PER_RING)];
        }
    }

    void pushToStrips(uint8_t brightness, uint16_t maxCurrentMa = DEFAULT_MAX_MA) {
        if (brightness == 0) {
            _top.clear(); _bottom.clear();
            _top.show();  _bottom.show();
            _currentMa = 16;
            return;
        }
        RGBColor outT[LEDS_PER_RING], outB[LEDS_PER_RING];
        uint32_t sumRgb = 0;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            outT[i].r = gamma8((uint8_t)(((uint16_t)_bufTop[i].r * brightness) / 255));
            outT[i].g = gamma8((uint8_t)(((uint16_t)_bufTop[i].g * brightness) / 255));
            outT[i].b = gamma8((uint8_t)(((uint16_t)_bufTop[i].b * brightness) / 255));
            outB[i].r = gamma8((uint8_t)(((uint16_t)_bufBot[i].r * brightness) / 255));
            outB[i].g = gamma8((uint8_t)(((uint16_t)_bufBot[i].g * brightness) / 255));
            outB[i].b = gamma8((uint8_t)(((uint16_t)_bufBot[i].b * brightness) / 255));
            sumRgb += outT[i].r + outT[i].g + outT[i].b + outB[i].r + outB[i].g + outB[i].b;
        }
        uint32_t estMa = 16 + (sumRgb * 185UL) / 2550UL;
        uint16_t scale256 = 256;
        if (estMa > maxCurrentMa && estMa > 20) {
            scale256 = (uint16_t)(((uint32_t)(maxCurrentMa - 16) * 256UL) / (estMa - 16));
            estMa = maxCurrentMa;
        }
        _currentMa = (uint16_t)estMa;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _top.setPixelColor(i, _top.Color((outT[i].r * scale256) >> 8, (outT[i].g * scale256) >> 8, (outT[i].b * scale256) >> 8));
            _bottom.setPixelColor(i, _bottom.Color((outB[i].r * scale256) >> 8, (outB[i].g * scale256) >> 8, (outB[i].b * scale256) >> 8));
        }
        _top.show();
        _bottom.show();
    }
};
