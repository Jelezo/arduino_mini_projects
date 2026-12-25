#pragma once

#include <config_pins.h>
#include <stdint.h>

// трансформаторный датчик тока
namespace sensor
{
    // свойства
    namespace property
    {
        constexpr uint8_t PIN = A0;
        constexpr float K_TRANSFORM = 5.47f; // коэфициент трансформации Ампер / Вольт
    }
}

// настройки
namespace set_measurement

{
    constexpr uint32_t PAUSE_MS = 2000;

    constexpr uint16_t PERIOD_MS = 20; // период сети : 1/50 Гц = 0,020 с

    constexpr uint16_t COUNT_PERIODS = 5; // число периодов
    constexpr uint16_t STEP_US = 500;     // шаг замера, мкс

    // число замеров за указанное число периодов
    constexpr uint32_t COUNT_POINTS = COUNT_PERIODS *
                                      1000 *
                                      PERIOD_MS /
                                      STEP_US;
}