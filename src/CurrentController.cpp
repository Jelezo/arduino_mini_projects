#include "CurrentController.h"

CurrentController::CurrentController(uint8_t pin,
                                     float k_transform,
                                     uint16_t step_us) : _pin(pin),
                                                         _k_transform(k_transform),
                                                         _step_us(step_us) {}

void CurrentController::begin()
{
    pinMode(_pin, INPUT);
}

uint16_t CurrentController::readRaw()
{
    return analogRead(_pin);
}

void CurrentController::writeRaw()

{
    for (uint32_t i = 0; i < _count_points; i++)
    {
        uint32_t val = (readRaw() > _adc_resolution_max) ? _adc_resolution_max : readRaw();
        _values[i] = (val < 0) ? 0 : val;

        delayMicroseconds(_step_us);
    }
}

uint32_t CurrentController::getCenterValue()
{
    uint32_t sumValues = 0;
    for (uint32_t i = 0; i < _count_points; i++)
    {
        sumValues += _values[i];
    }

    uint32_t centerValue = sumValues / _count_points;

    return centerValue;
}

uint32_t CurrentController::normalizeValues(uint32_t mean)
{
    uint32_t sumSquares = 0;
    for (uint32_t i = 0; i < _count_points; i++)
    {
        int64_t normal = _values[i] - mean;
        sumSquares += normal * normal;
    }

    return sumSquares;
}

float CurrentController::getTrueRMS(uint32_t sumSquares)
{
    return (float)sqrt(sumSquares);
}

float CurrentController::update()
{
    writeRaw();

    return getTrueRMS(
        normalizeValues(
            getCenterValue()));
}
