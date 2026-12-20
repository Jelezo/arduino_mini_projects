#pragma once
#include <Arduino.h>

class DigitalOutput
{
protected:
    uint8_t _pin;
    bool _state = false;
    uint32_t _lastToggleTime = 0;

public:
    DigitalOutput(uint8_t pin);

    void begin();
    void on();
    void off();
    void toggle();
    bool isOn() const;
    void blink(uint32_t intervalMs = 500);
};
