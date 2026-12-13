#pragma once
#include <Arduino.h>

class DigitalOutput
{
protected:
    uint8_t _pin;
    bool _state;
    uint32_t _lastToggleTime;

public:
    DigitalOutput(uint8_t pin);
    // virtual ~DigitalOutput() = default;

    void begin();
    void on();
    void off();
    void toggle();
    bool isOn() const;
    void blink(uint32_t intervalMs = 500);
};
