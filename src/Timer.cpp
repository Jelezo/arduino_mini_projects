#include "Timer.h"

Timer::Timer(uint32_t intervalMs) : _intervalMs(intervalMs) {}

void Timer::start()
{
    _startTime = millis(); // засекает время
    _state = State::RUNNING;
}

void Timer::stop()
{
    _state = State::IDLE;
}

bool Timer::isRunning() const
{
    return _state == State::RUNNING;
}

bool Timer::isEnd()
{
    if (_state != State::RUNNING)
        return false;

    if (millis() - _startTime >= _intervalMs)
    {
        _state = State::FINISHED;
        return true;
    }
    return false;
}

bool Timer::isFinished() const
{
    return _state == State::FINISHED;
}