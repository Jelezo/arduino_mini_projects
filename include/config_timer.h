#pragma once
#include <stdint.h>

// таймер для насоса
namespace SetTimer
{
    // длительность таймера в минутах
    constexpr uint32_t DURATION_MINUTES = 15UL;

    //  минуты переведены  в миллисекундах
    constexpr uint32_t INTERVAL_MS = 60UL *   // секунды
                                     1000UL * // миллисекунды
                                     DURATION_MINUTES;

}
