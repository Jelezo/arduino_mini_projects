#pragma once
#include <Arduino.h>

// таймер для насоса
namespace SetTimer
{
    constexpr uint32_t SET_DURATION_MINUTES = 15; // длительность таймера в минутах
    constexpr uint32_t INTERVAL_MS =
        60 * 1000U * SET_DURATION_MINUTES; //  минуты переведены  в миллисекундах

    // constexpr uint32_t INTERVAL_MS = 5 * 1000U; // для теста

}
