#pragma once
#include <stdint.h>
#include <Arduino.h>

// любая индикация
namespace indicator
{
    namespace sound
    {
        constexpr uint8_t BUZZER = D10; // звуковая индикация
    }

    namespace light
    {
        constexpr uint8_t BASE_BOARD = D13;         // светодиод на основной плате
        constexpr uint8_t GREEN = D12;              // состояние: OFF. @note при выключении по таймеру будет мигать
        constexpr uint8_t RED = D11;                // состояние: ON
        constexpr uint16_t BLINK_INTERVAL_MS = 500; // интервал мигания. @note По умолчанию 500 мс

    }
}

// о реле
namespace relay_module
{
    constexpr uint8_t PIN = D9;

    // режим насоса
    enum PumpMode
    {
        OFF,
        ON
    };

}

// кнопка управления
namespace button
{
    // все кнопки управления

    constexpr int CONTROL_PANEL = D8; /// кнопка на плате упраления. @note  по умолчанию D8. для теста - D7
    constexpr int BASE_BOARD = D7;    // кнопка на основной плате

    // длительности связанные с чтением кнопки
    namespace duration
    {
        // задержка от дребезга.
        // По умолчанию примерно 60-150 ms
        constexpr int BOUNCE_TIME_MS = 100;

        // время после  которого нажатие можно считать двойным.
        // По умолчанию 1300
        constexpr int DOUBLE_TIME_MS = 1000;
    }

}

// тип команды для управления
enum class Message
{
    NONE,        //
    COMMAND_OFF, //
    COMMAND_ON   //
};

// состояние кнопки
struct ConfigStateSwitch
{
    unsigned long on_time = 0;         // время включения
    unsigned long last_swith_time = 0; // время последенего нажатия
    bool reading = false;              // текущее сотояние кнопки
    bool last_reading = false;         // флаг последнего состояния
    bool single = false;               // флаг одиночного нажатия
    bool multi = false;                // флаг двойного нажатия
};

// состояние кнопки
ConfigStateSwitch StateSwitch;
