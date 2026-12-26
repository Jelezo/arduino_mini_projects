#pragma once

#include <stdint.h>
#include <Arduino.h>
#include "config_board_adc.h"
#include "config_current_sensor.h"
#include "config_pump.h"

class RmsMeter
{
private:
    uint8_t _pin; // пин
    static constexpr uint32_t _count_points = set_measurement::COUNT_POINTS;
    static constexpr uint32_t _adc_resolution_max = ADC_RESOLUTION_MAX;
    static constexpr float _current_limit = pump_current::NORMAL;
    float _k_transform;
    uint16_t _step_us;

    int64_t _values[_count_points] = {};

    // состояние "рассчет выполнен"
    bool _state = false;
    bool _overcurrent = false;

public:
    RmsMeter(uint8_t pin,
             float k_transform = sensor::property::K_TRANSFORM,
             uint16_t step_us = set_measurement::STEP_US);

    /// инициализация
    void begin();

    /// 1. чтение с АЦП
    uint16_t readRaw();

    /// 2. запись сырых данных
    void writeRaw();

    /// 3. получить центра набора данных
    uint32_t getCenterValue();

    /// 4. нормалтзовать данные (вычесть центр набора)
    uint32_t normalizeValues(uint32_t mean);

    /// 5. получить значение тока
    float getTrueRMS(uint32_t sumSquares);

    /// @brief полная функция читающая и возвращающая значения тока
    /// @return Величина тока, протекающего по проводу в Амперах
    float getAmper();

    /// @brief проверка о выполненности измерения
    /// @return true - выполнено, false - не выполнено
    bool isCalculate() const;

    /// @brief сброс флага выполнен расчёт
    void doneReset();

    /// @brief проверка перегрузки по току c указанным лимитом
    /// @param limit значение тока нормально работающего насоса
    /// @retval true - если рассчитанное значение больше сравниваемого,
    /// @retval false - если рассчитанное значение меньше или равно сравниваемому
    bool hasOvercurrent();
};
