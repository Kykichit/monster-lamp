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

    // Короткая системная вспышка-индикатор
    void triggerBeacon(RGBColor color, uint8_t flashes = 3) {
        _beaconColor = color;
        _beaconFlashesLeft = flashes * 2;
        _beaconStepMs = millis();
    }

    void update(const LampState& st, float fadeMultiplier) {
        const uint32_t now = millis();
        const uint32_t dt = (now >= _lastMs) ? (now - _lastMs) : 11;
        _lastMs = now;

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
            case FX_TOXIC:     renderBreathe(st); break;
            case FX_REACTOR:   renderReactor(st); break;
            case FX_LIGHTNING: renderLightning(now, st); break;
            case FX_FIRE:      renderFire(dt, st); break;
            case FX_SPECTRUM:  renderSpectrum(st); break;
            case FX_HEARTBEAT: renderHeartbeat(now, st); break;
            case FX_SLEEP:     renderSleep(st); break;
            case FX_AURORA:    renderAurora(st); break;
            case FX_STUDIO:    renderStudio(st); break;
            default:           renderBreathe(st); break;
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

    static RGBColor scaleRgb(RGBColor c, uint8_t scale) {
        return {
            (uint8_t)(((uint16_t)c.r * scale) >> 8),
            (uint8_t)(((uint16_t)c.g * scale) >> 8),
            (uint8_t)(((uint16_t)c.b * scale) >> 8)
        };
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

    static void rgbToHsv(RGBColor c, uint8_t& h, uint8_t& s, uint8_t& v) {
        uint8_t mx = max(c.r, max(c.g, c.b));
        uint8_t mn = min(c.r, min(c.g, c.b));
        v = mx;
        uint8_t d = mx - mn;
        if (mx == 0 || d == 0) {
            h = 0;
            s = 0;
            return;
        }
        s = (uint8_t)(((uint16_t)d * 255) / mx);
        int16_t hue = 0;
        if (mx == c.r)      hue = (43 * (int16_t)(c.g - c.b)) / d;
        else if (mx == c.g) hue = 85 + (43 * (int16_t)(c.b - c.r)) / d;
        else                hue = 171 + (43 * (int16_t)(c.r - c.g)) / d;
        h = (uint8_t)(hue & 0xFF);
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

    // 0. ПОСТОЯННЫЙ СВЕТ
    void renderStatic(const LampState& st) {
        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufTop[i] = cTop;
            _bufBot[i] = cBot;
        }
    }

    // 1. ДЫХАНИЕ (в выбранном цвете палитры, с мягким сдвигом фазы между кольцами)
    void renderBreathe(const LampState& st) {
        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;
        RGBColor lowTop = scaleRgb(cTop, 22);
        RGBColor lowBot = scaleRgb(cBot, 22);
        uint8_t baseAngle = (uint8_t)(_phase >> 9);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t wBot = sin8_fast(baseAngle + i * 10);
            uint8_t wTop = sin8_fast(baseAngle - 38 + i * 10);
            _bufBot[i] = blendRgb(lowBot, cBot, wBot);
            _bufTop[i] = blendRgb(lowTop, cTop, wTop);
        }
    }

    // 2. ПЕРЕТЕКАНИЕ (орбитальная волна между нижним и верхним кольцом в выбранных цветах)
    void renderReactor(const LampState& st) {
        fadeBuf(_bufTop, 28);
        fadeBuf(_bufBot, 28);
        uint8_t vertWave = sin8_fast((uint8_t)(_phase >> 9));
        uint8_t rotIdx = (uint8_t)((_phase >> 10) % LEDS_PER_RING);
        uint8_t nextIdx = (rotIdx + 1) % LEDS_PER_RING;

        RGBColor coreT = st.colorTop;
        RGBColor coreB = st.splitColors ? st.colorBottom : st.colorTop;
        RGBColor hotT  = blendRgb(coreT, {255, 255, 255}, 105);
        RGBColor hotB  = blendRgb(coreB, {255, 255, 255}, 105);
        uint8_t topGain = vertWave;
        uint8_t botGain = 255 - vertWave;

        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            bool isHead = (i == rotIdx || i == nextIdx);
            uint8_t kT = isHead ? topGain : (topGain >> 1);
            uint8_t kB = isHead ? botGain : (botGain >> 1);
            _bufTop[i] = blendRgb(_bufTop[i], isHead ? hotT : coreT, kT >> 1);
            _bufBot[i] = blendRgb(_bufBot[i], isHead ? hotB : coreB, kB >> 1);
        }
    }

    // 3. ГРОЗА (вспышки молний и послесвечение, окрашенные выбранным цветом палитры)
    void renderLightning(uint32_t now, const LampState& st) {
        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;
        RGBColor glowT = scaleRgb(cTop, 20);
        RGBColor glowB = scaleRgb(cBot, 20);

        fadeBuf(_bufTop, 36);
        fadeBuf(_bufBot, 36);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            if (_bufTop[i].r < glowT.r) _bufTop[i].r = glowT.r;
            if (_bufTop[i].g < glowT.g) _bufTop[i].g = glowT.g;
            if (_bufTop[i].b < glowT.b) _bufTop[i].b = glowT.b;
            if (_bufBot[i].r < glowB.r) _bufBot[i].r = glowB.r;
            if (_bufBot[i].g < glowB.g) _bufBot[i].g = glowB.g;
            if (_bufBot[i].b < glowB.b) _bufBot[i].b = glowB.b;
        }
        if (now >= _nextBoltMs) {
            if (_boltStage == 0) {
                uint8_t pos = random(0, LEDS_PER_RING);
                RGBColor boltT = blendRgb(cTop, {255, 255, 255}, 165);
                for (uint8_t k = 0; k < 4; k++) {
                    _bufTop[(pos + k) % LEDS_PER_RING] = boltT;
                }
                _boltStage = 1;
                _nextBoltMs = now + random(35, 85);
            } else if (_boltStage == 1) {
                RGBColor hiB = blendRgb(cBot, {255, 255, 255}, 125);
                RGBColor midB = scaleRgb(cBot, 200);
                for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
                    _bufBot[i] = (random(0, 10) > 3) ? hiB : midB;
                }
                _boltStage = (random(0, 10) > 4) ? 2 : 0;
                _nextBoltMs = now + (_boltStage == 2 ? 55 : random(400, 2200 - st.speed * 6));
            } else {
                RGBColor flashT = blendRgb(cTop, {255, 255, 255}, 190);
                RGBColor flashB = blendRgb(cBot, {255, 255, 255}, 95);
                for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
                    _bufTop[i] = flashT;
                    _bufBot[i] = flashB;
                }
                _boltStage = 0;
                uint32_t maxGap = (st.speed > 220) ? 600 : (2400 - (uint32_t)st.speed * 8);
                _nextBoltMs = now + random(280, max((uint32_t)350, maxGap));
            }
        }
    }

    // Окраска физики пламени в любой выбранный цвет (угли -> насыщенное пламя -> горячие языки)
    static RGBColor heatToTintedColor(uint8_t temperature, RGBColor base) {
        uint8_t t192 = (uint8_t)(((uint16_t)temperature * 191) / 255);
        uint8_t heatramp = (t192 & 0x3F) << 2;
        if (t192 > 0x80) {
            return blendRgb(base, {255, 245, 215}, (uint8_t)((heatramp * 165) >> 8));
        }
        if (t192 > 0x40) {
            return scaleRgb(base, (uint8_t)(105 + ((uint16_t)heatramp * 150 >> 8)));
        }
        return scaleRgb(base, (uint8_t)(((uint16_t)heatramp * 105) >> 8));
    }

    // 4. ЖИВОЙ ОГОНЬ (пламя любого выбранного цвета: оранжевого, неоново-зелёного, фиолетового, синего!)
    void renderFire(uint32_t dt, const LampState& st) {
        _fireAccMs += dt;
        uint32_t stepMs = 45 - ((uint32_t)st.speed * 30 / 255);
        if (_fireAccMs < stepMs) return;
        _fireAccMs = 0;

        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;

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
            _bufBot[i] = heatToTintedColor(max((uint8_t)70, _heatBot[i]), cBot);
            _bufTop[i] = heatToTintedColor(_heatTop[i], cTop);
        }
    }

    // 5. РАДУГА (спектр с учётом выбранной насыщенности и стартового сдвига оттенка палитры)
    void renderSpectrum(const LampState& st) {
        uint8_t hT, sT, vT, hB, sB, vB;
        rgbToHsv(st.colorTop, hT, sT, vT);
        rgbToHsv(st.splitColors ? st.colorBottom : st.colorTop, hB, sB, vB);
        uint8_t satT = max((uint8_t)75, sT);
        uint8_t satB = max((uint8_t)75, sB);
        uint8_t valT = max((uint8_t)110, vT);
        uint8_t valB = max((uint8_t)110, vB);

        uint8_t baseHue = (uint8_t)(_phase >> 10);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufBot[i] = hsvToRgb(baseHue + hB + i * 16, satB, valB);
            _bufTop[i] = hsvToRgb(baseHue + hT + 36 + i * 16, satT, valT);
        }
    }

    // 6. ПУЛЬС (двойной удар сердца с поддержкой раздельных цветов колец)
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
        RGBColor baseT = st.colorTop;
        RGBColor baseB = st.splitColors ? st.colorBottom : st.colorTop;
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            _bufBot[i] = scaleRgb(baseB, ampBot);
            _bufTop[i] = scaleRgb(baseT, ampTop);
        }
    }

    // 7. НОЧНИК (очень мягкое спокойное свечно-бархатное тление выбранного цвета)
    void renderSleep(const LampState& st) {
        RGBColor cTop = st.colorTop;
        RGBColor cBot = st.splitColors ? st.colorBottom : st.colorTop;
        uint8_t slowWave = sin8_fast((uint8_t)(_phase >> 11));
        uint8_t scaleT = 175 + (slowWave >> 2);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t local = sin8_fast((uint8_t)((_phase >> 11) + i * 24));
            uint8_t scaleB = 185 + (local >> 2);
            _bufBot[i] = scaleRgb(cBot, scaleB);
            _bufTop[i] = scaleRgb(cTop, scaleT);
        }
    }

    // 8. СИЯНИЕ (переливы северного сияния вокруг выбранного на палитре оттенка!)
    void renderAurora(const LampState& st) {
        uint8_t hT, sT, vT, hB, sB, vB;
        rgbToHsv(st.colorTop, hT, sT, vT);
        rgbToHsv(st.splitColors ? st.colorBottom : st.colorTop, hB, sB, vB);
        uint8_t satT = (sT < 35) ? 60 : max((uint8_t)170, sT);
        uint8_t satB = (sB < 35) ? 60 : max((uint8_t)170, sB);

        uint8_t t1 = (uint8_t)(_phase >> 10);
        uint8_t t2 = (uint8_t)(_phase >> 11);
        for (uint8_t i = 0; i < LEDS_PER_RING; i++) {
            uint8_t w1 = sin8_fast(t1 + i * 32);
            uint8_t w2 = sin8_fast(t2 * 3 - i * 28);
            uint8_t mix = (uint8_t)(((uint16_t)w1 + w2) >> 1);
            int16_t offB = ((int16_t)mix - 128) * 38 / 128;
            int16_t offT = ((int16_t)w2 - 128) * 44 / 128;
            _bufBot[i] = hsvToRgb((uint8_t)(hB + offB), satB, 145 + (w2 >> 1));
            _bufTop[i] = hsvToRgb((uint8_t)(hT + offT), satT, 135 + (w1 >> 1));
        }
    }

    // 9. ПО ДИОДАМ (16 LED)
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
