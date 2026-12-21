#pragma once
#include <stdint.h>

namespace duration
{
    constexpr int TOTAL_DURATION_MS = 1000;      // длительность всего звука
    constexpr int PLAY_STOP_MS = 200;            // длительность сигнала выключения
    constexpr int TONE_MS = 40;                  // длительность тона
    constexpr int PAUSE_BETWEEN_SOUNDS_MS = 100; // пауза между звуками
    constexpr uint32_t SESSION_SOUND_MS =
        (TOTAL_DURATION_MS - 2 * PAUSE_BETWEEN_SOUNDS_MS) / 3; // длительность одного сигнала из 3х
}

namespace freq
{
    constexpr int BASE_FREQ_HZ = 1900;                    // частота баззера
    constexpr int INTERVAL_HZ = 300;                      // величина на которую изменяется частота баззера для создания тона
    constexpr int TONE_1_HZ = BASE_FREQ_HZ + INTERVAL_HZ; // тон выше
    constexpr int TONE_2_HZ = BASE_FREQ_HZ + 2 * INTERVAL_HZ;

    constexpr int notes[] = {BASE_FREQ_HZ,
                             TONE_1_HZ,
                             TONE_2_HZ};

    constexpr int length = sizeof(notes) / sizeof(notes[0]);
}
