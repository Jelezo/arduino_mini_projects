#pragma once
#include <Arduino.h>
#include "config_timer.h"

class Timer
{
private:
    enum class State
    {
        IDLE,    // отстановлен / не запущен
        RUNNING, // идет отсчет
        FINISHED // время истекло
    };

    const uint32_t _intervalMs = SetTimer::INTERVAL_MS; // длительность таймера в ms
    uint32_t _startTime = 0;                            // Время старта таймера
    State _state = State::IDLE;

public:
    void start();
    void stop();
    bool isRunning() const;  // true если работает таймер
    bool isFinished() const; // возвращает true если был включен
    bool isEnd();            // возвращает true когда время вышло
};
