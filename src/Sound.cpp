#include "Sound.h"

Sound::Sound(uint8_t pin)
    : _pin(pin) {}

void Sound::begin()
{
    pinMode(_pin, OUTPUT);
}

void Sound::off()
{
    noTone(_pin);
}

/*
void Sound::beep()
{
    // Первый пик
    tone(_pin, freq::BASE_FREQ_HZ, duration::TONE_MS);
    delay(duration::TONE_MS + duration::PAUSE_BETWEEN_SOUNDS_MS); // Ждём окончания звука + паузу тишины

    // Второй пик
    tone(_pin, freq::BASE_FREQ_HZ, duration::TONE_MS);
    delay(duration::TONE_MS); // Ждём завершения второго звука

    off();
}*/

void Sound::beep(uint8_t count)
{
    for (uint8_t i = 0; i < count; i++)
    {
        tone(_pin, freq::BASE_FREQ_HZ + 100, duration::TONE_MS);
        delay(duration::TONE_MS);

        if (i < count - 1)
        {
            delay(duration::PAUSE_BETWEEN_SOUNDS_MS);
        }
    }
    noTone(_pin);
}

void Sound::playStart()
{
    beep(2);
}

void Sound::playStop()
{
    beep(3);
}

/*
void Sound::playStop()
{
    tone(_pin, freq::BASE_FREQ_HZ, duration::PLAY_STOP_MS);
}*/

void Sound::playStartup()
{
    for (int numFreq = 0; numFreq < freq::length; numFreq++)
    {
        tone(_pin, freq::notes[numFreq], duration::SESSION_SOUND_MS);
        delay(duration::PAUSE_BETWEEN_SOUNDS_MS);
    }
    off();
}
