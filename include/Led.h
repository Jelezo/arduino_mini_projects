#pragma once
#include "DigitalOutput.h"

class Led : public DigitalOutput
{
public:
    Led(uint8_t pin)
        : DigitalOutput(pin) {}
};
