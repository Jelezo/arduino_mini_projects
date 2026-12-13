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
        constexpr int BOUNCE_TIME_MS_DEFAULT_60 = 60;     // значение по умолчанию примерно 60-150 ms
        constexpr int DOUBLE_TIME_MS_DEFAULT_1300 = 1300; // значение по умолчанию
        constexpr int BOUNCE_TIME_MS = 100;               // от дребезга
        constexpr int DOUBLE_TIME_MS = 1000;              // время после после которого нажатие можно считать двойным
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
    unsigned long on_time = 0;         // время вкоючения
    unsigned long last_swith_time = 0; // время последенего нажатия
    bool reading = false;              // текущее сотояние
    bool last_reading = false;         // флаг последнего состояния
    bool single = false;               // флаг одиночного нажатия
    bool multi = false;                // флаг двойного нажатия
    bool FAST_OFF = false;             // флаг корректровки для быстрого отключения
};

// состояние кнопки
ConfigStateSwitch StateSwitch;
