#pragma once
#include <Arduino.h>
#include "config_pins.h"

class ButtonController
{
private:
    uint8_t _pinPanel;
    uint8_t _pinBoard;
    unsigned long _bounceTimeMs;
    unsigned long _doubleTimeMs;

    // Внутренние состояния (заменяют глобальную структуру StateSwitch)
    bool _reading = false;
    bool _lastReading = false;
    unsigned long _onTime = 0;
    unsigned long _lastSwitchTime = 0;
    bool _single = false;
    bool _multi = false;

public:
    ButtonController(uint8_t pinPanel,
                     uint8_t pinBoard,
                     unsigned long bounceTimeMs = button::duration::BOUNCE_TIME_MS,
                     unsigned long doubleTimeMs = button::duration::DOUBLE_TIME_MS);

    void begin();

    // Основной метод опроса: принимает текущее состояние реле и возвращает команду
    Message update(bool isRelayOn);

    // Сброс флагов кликов (вызывается при выключении по таймеру)
    void reset();

    // Геттер для функции indicationAfterOffTimer()
    bool isSinglePressed() const;
};
