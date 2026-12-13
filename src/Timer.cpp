#include "Timer.h"

void Timer::start()
{
    _startTime = millis(); // засекает время
    _isRunning = true;     // ставит флаг работы
    _isFinished = false;   //  ставим флаг  работал ли он
}

void Timer::stop()
{
    _isRunning = false;
}

bool Timer::isRunning() const
{
    return _isRunning;
}

bool Timer::isEnd()
{
    if (!_isRunning)
        return false;

    if (millis() - _startTime >= _intervalMs)
    {
        _isRunning = false; // останавливается после срабатывания
        _isFinished = true;
        return true;
    }
    return false;
}

bool Timer::isFinished() const
{
    return _isFinished;
}