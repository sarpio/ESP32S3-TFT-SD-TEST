#pragma once
#include <Arduino.h>

class Encoder {
public:
    enum Event : uint8_t {
        NONE,
        RIGHT,
        LEFT,
        BUTTON
    };

    Encoder(uint8_t pinS1, uint8_t pinS2, uint8_t pinKey,
            bool usePullups = true,
            uint8_t stepsPerDetent = 4,
            uint16_t buttonDebounceMs = 30);

    void begin();
    Event read();

    void setStepsPerDetent(uint8_t steps);
    void setButtonDebounceMs(uint16_t ms);

private:
    uint8_t _s1, _s2, _key;
    bool _usePullups;

    uint8_t _lastAB = 0;
    int _accum = 0;

    uint8_t _lastBtn = HIGH;
    uint32_t _lastBtnChange = 0;
    bool _buttonReported = false;

    uint8_t _stepsPerDetent;
    uint16_t _buttonDebounceMs;
};
