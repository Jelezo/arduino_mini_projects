#pragma once

#include <stdint.h>
#include <Arduino.h>

#include "config_sounds.h"
#include "Led.h"

class Sound
{
protected:
    uint8_t _pin;
    void beep(uint8_t count); // функция задающая чиcло пиков

public:
    Sound(uint8_t pin);

    void begin();
    void off();         // принудительно выключить звук если использовалась функция tone() без длительности
    void playStart();   // звук включения насоса
    void playStop();    // звук выключения насоса
    void playStartup(); // звук включения (приветсвие) платы при подаче питания
};
