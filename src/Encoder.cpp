#include "Encoder.h"

static const int8_t ENC_TABLE[16] = {
    0, -1, +1,  0,
    +1,  0,  0, -1,
    -1,  0,  0, +1,
    0, +1, -1,  0
};

Encoder::Encoder(uint8_t pinS1, uint8_t pinS2, uint8_t pinKey,
                 bool usePullups,
                 uint8_t stepsPerDetent,
                 uint16_t buttonDebounceMs)
    : _s1(pinS1), _s2(pinS2), _key(pinKey),
      _usePullups(usePullups),
      _stepsPerDetent(stepsPerDetent),
      _buttonDebounceMs(buttonDebounceMs) {}

void Encoder::begin() {
    if (_usePullups) {
        pinMode(_s1, INPUT_PULLUP);
        pinMode(_s2, INPUT_PULLUP);
        pinMode(_key, INPUT_PULLUP);
    } else {
        pinMode(_s1, INPUT);
        pinMode(_s2, INPUT);
        pinMode(_key, INPUT);
    }

    uint8_t a = digitalRead(_s1);
    uint8_t b = digitalRead(_s2);
    _lastAB = (a << 1) | b;

    _lastBtn = digitalRead(_key);
    _lastBtnChange = millis();
    _buttonReported = false;
}

Encoder::Event Encoder::read() {
    // --- enkoder ---
    uint8_t a = digitalRead(_s1);
    uint8_t b = digitalRead(_s2);
    uint8_t ab = (a << 1) | b;

    uint8_t idx = (_lastAB << 2) | ab;
    int8_t step = ENC_TABLE[idx];
    _lastAB = ab;

    if (step != 0) {
        _accum += step;
        if (_accum >= (int)_stepsPerDetent) {
            _accum = 0;
            return RIGHT;
        }
        if (_accum <= -(int)_stepsPerDetent) {
            _accum = 0;
            return LEFT;
        }
    }

    // --- przycisk ---
    uint8_t btn = digitalRead(_key);
    if (btn != _lastBtn) {
        _lastBtn = btn;
        _lastBtnChange = millis();
        _buttonReported = false;
    }

    if (!_buttonReported &&
            btn == LOW &&
            (millis() - _lastBtnChange) >= _buttonDebounceMs) {
        _buttonReported = true;
        return BUTTON;
    }

    return NONE;
}

void Encoder::setStepsPerDetent(uint8_t steps) {
    _stepsPerDetent = max<uint8_t>(1, steps);
}

void Encoder::setButtonDebounceMs(uint16_t ms) {
    _buttonDebounceMs = ms;
}
