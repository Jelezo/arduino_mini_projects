#pragma once
#include "DigitalOutput.h"

class Relay : public DigitalOutput
{
public:
    Relay(uint8_t pin)
        : DigitalOutput(pin) {}

    // можно добить уникальные методы для  Relay
};
