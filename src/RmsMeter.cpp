#include "RmsMeter.h"

RmsMeter::RmsMeter(uint8_t pin,
                   float k_transform,
                   uint16_t step_us) : _pin(pin),
                                       _k_transform(k_transform),
                                       _step_us(step_us) {}

void RmsMeter::begin()
{
    pinMode(_pin, INPUT);
}

uint16_t RmsMeter::readRaw()
{
    return analogRead(_pin);
}

void RmsMeter::writeRaw()

{
    for (uint32_t i = 0; i < _count_points; i++)
    {
        uint32_t val = (readRaw() > _adc_resolution_max) ? _adc_resolution_max : readRaw();
        _values[i] = (val < 0) ? 0 : val;

        delayMicroseconds(_step_us);
    }
}

uint32_t RmsMeter::getCenterValue()
{
    uint32_t sumValues = 0;
    for (uint32_t i = 0; i < _count_points; i++)
    {
        sumValues += _values[i];
    }

    uint32_t centerValue = sumValues / _count_points;

    return centerValue;
}

uint32_t RmsMeter::normalizeValues(uint32_t mean)
{
    uint32_t sumSquares = 0;
    uint64_t normal = 0;

    for (uint32_t i = 0; i < _count_points; i++)
    {
        normal = _values[i] - mean;
        sumSquares += normal * normal;
    }

    return sumSquares;
}

float RmsMeter::getTrueRMS(uint32_t sumSquares)
{
    float rawRms = (float)sqrt(sumSquares);

    float amper = rawRms /
                  _adc_resolution_max *
                  VREF *
                  _k_transform;

    _state = true;
    return amper;
}

float RmsMeter::getAmper()
{
    writeRaw();

    return getTrueRMS(
        normalizeValues(
            getCenterValue()));
}

bool RmsMeter::isCalculate() const
{
    return _state;
}

void RmsMeter::doneReset()
{
    _state = false;
}

bool RmsMeter::hasOvercurrent()
{
    _overcurrent = getAmper() > _current_limit ? true : false;
    return _overcurrent;
}