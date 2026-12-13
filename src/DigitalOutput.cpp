#include "DigitalOutput.h"

DigitalOutput::DigitalOutput(uint8_t pin)
    : _pin(pin),
      _state(false) {}

void DigitalOutput::begin()
{
    pinMode(_pin, OUTPUT);
    off();
}

void DigitalOutput::off()
{
    _state = false;
    digitalWrite(_pin, LOW);
}

void DigitalOutput::on()
{
    _state = true;
    digitalWrite(_pin, HIGH);
}

bool DigitalOutput::isOn() const
{
    return _state;
}

void DigitalOutput::toggle()
{
    _state ? off() : on();
}

void DigitalOutput::blink(uint32_t intervalMs)
{
    if (millis() - _lastToggleTime >= intervalMs)
    {
        _lastToggleTime = millis();
        _state = !_state;
        digitalWrite(_pin, _state ? HIGH : LOW);
    }
}