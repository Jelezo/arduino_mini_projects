#pragma once

#include "Relay.h"
#include "Led.h"
#include "Sound.h"

class RelayChannel
{
private:
    Relay &_relay;  // ссылка на существующее реле
    Led &_redLed;   // ссылка на существующий красный светодиод
    Led &_greenLed; // ссылка на существующий зеленый светодиод
    Led &_baseLed;  // ссылка  на существующий  светодиод главной платы
    Sound &_beep;   // ссылка на баззер

public:
    RelayChannel(Relay &relay,
                 Led &redLed,
                 Led &greenLed,
                 Led &baseLed,
                 Sound &beep) : _relay(relay),
                                _redLed(redLed),
                                _greenLed(greenLed),
                                _baseLed(baseLed),
                                _beep(beep) {}

    void on();
    void off();
    void toggle();
    bool isOn() const;
};