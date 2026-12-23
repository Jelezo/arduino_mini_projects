#pragma once

#include <stdint.h>
#include <Arduino.h>
#include "config_board_adc.h"
#include "config_current_sensor.h"

class CurrentController
{
private:
    uint8_t _pin;
    static constexpr uint32_t _count_points = set_measurement::COUNT_POINTS;
    static constexpr uint32_t _adc_resolution_max = ADC_RESOLUTION_MAX;
    float _k_transform;
    uint16_t _step_us;

    int64_t _values[_count_points] = {};

public:
    CurrentController(uint8_t pin,
                      float k_transform = sensor::property::K_TRANSFORM,
                      uint16_t step_us = set_measurement::STEP_US);

    void begin();                            // инициализация
    uint16_t readRaw();                      // 1. чтение с АЦП
    void writeRaw();                         // 2. запись сырых данных
    uint32_t getCenterValue();               // 3. получить центра набра данных
    uint32_t normalizeValues(uint32_t mean); // 4. нормалтзовать данные (вычесть центр набора)
    float getTrueRMS(uint32_t sumSquares);   // 5. получить значение тока
    float update();
};
