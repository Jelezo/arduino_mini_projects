#pragma once
#include <stdint.h>
#include "config_pins.h"

class ButtonController
{
private:
    uint8_t _pinPanel;
    uint8_t _pinBoard;
    uint32_t _bounceTimeMs;
    uint32_t _doubleTimeMs;

    // Внутренние состояния (заменяют глобальную структуру StateSwitch)
    bool _reading = false;
    bool _lastReading = false;
    uint32_t _onTime = 0;
    uint32_t _lastSwitchTime = 0;
    bool _single = false;
    bool _multi = false;

public:
    ButtonController(uint8_t pinPanel,
                     uint8_t pinBoard,
                     uint32_t bounceTimeMs = button::duration::BOUNCE_TIME_MS,
                     uint32_t doubleTimeMS = button::duration::DOUBLE_TIME_MS);

    void begin();

    // Основной метод опроса: принимает текущее состояние реле и возвращает команду
    Message update(bool isRelayOn);

    // Сброс флагов кликов (вызывается при выключении по таймеру)
    void reset();

    // Геттер для функции indicationAfterOffTimer()
    bool isSinglePressed() const;
};
