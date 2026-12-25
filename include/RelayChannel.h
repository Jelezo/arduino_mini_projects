#pragma once

#include "Relay.h"
#include "Led.h"
#include "Sound.h"

class RelayChannel
{
private:
    /// ссылка на существующее реле
    Relay &_relay;

    /// ссылка на существующий красный светодиод
    Led &_redLed;

    /// ссылка на существующий зеленый светодиод
    Led &_greenLed;

    /// ссылка  на существующий  светодиод главной платы
    Led &_baseLed;

    /// ссылка на баззер
    Sound &_beep;

public:
    RelayChannel(Relay &relay,
                 Led &redLed,
                 Led &greenLed,
                 Led &baseLed,
                 Sound &beep);
    /// включение
    void on();

    /// @brief выключение
    void off();

    /// @brief переключение
    void toggle();

    /// @brief узнать состояние
    /// @return true - включен
    bool isOn() const;
};