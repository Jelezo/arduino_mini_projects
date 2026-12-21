#pragma once
#include <Arduino.h>

// любая индикация
namespace indicator
{
    namespace light
    {
        constexpr uint8_t BASE_BOARD = D13;    // светодиод на основной плате
        constexpr uint8_t GREEN = D12;         // состояние: OFF. @note при выключении по таймеру будет мигать
        constexpr uint8_t RED = D11;           // состояние: ON
        constexpr int BLINK_INTERVAL_MS = 500; // интервал мигания. @note По умолчанию 500 мс

    }

    namespace sound
    {
        constexpr uint8_t BUZZER = D10; // звуковая индикация
    }
}

//  сенсоры
namespace sensor
{
    // трансформаторный датчик тока
    namespace current
    {
        constexpr uint8_t PIN = A0;
    }
}

// о реле
namespace relay_module
{
    constexpr uint8_t PIN = D9;
}

// кнопки управления
namespace button
{
    constexpr uint8_t CONTROL_PANEL = D8; /// кнопка на плате упраления. @note  по умолчанию D8. для теста - D7
    constexpr uint8_t BASE_BOARD = D7;    // кнопка на основной плате

    // длительности связанные с чтением кнопки
    namespace duration
    {
        // задержка от дребезга.
        // По умолчанию примерно 60-150 ms
        constexpr uint32_t BOUNCE_TIME_MS = 100;

        // время после  которого нажатие можно считать двойным.
        // По умолчанию 1300
        constexpr uint32_t DOUBLE_TIME_MS = 1000;
    }

}

// тип команды для управления
enum class Message
{
    NONE,        //
    COMMAND_OFF, //
    COMMAND_ON   //
};
