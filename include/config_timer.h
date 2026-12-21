#pragma once
#include <stdint.h>

// таймер для насоса
namespace SetTimer
{
    // длительность таймера в минутах
    constexpr uint32_t SET_DURATION_MINUTES = 15UL;

    //  минуты переведены  в миллисекундах
    constexpr uint32_t INTERVAL_MS = 60UL *
                                     1000UL *
                                     SET_DURATION_MINUTES;

    // constexpr uint32_t INTERVAL_MS = 5 * 1000UL; // для теста

}
