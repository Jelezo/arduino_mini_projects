#include "ButtonController.h"

ButtonController::ButtonController(uint8_t pinPanel,
                                   uint8_t pinBoard,
                                   uint32_t bounceTimeMs,
                                   uint32_t doubleTimeMs) : _pinPanel(pinPanel),
                                                            _pinBoard(pinBoard),
                                                            _bounceTimeMs(bounceTimeMs),
                                                            _doubleTimeMs(doubleTimeMs) {}

void ButtonController::begin()
{
    pinMode(_pinPanel, INPUT);
    pinMode(_pinBoard, INPUT);
}

void ButtonController::reset()
{
    _single = false;
    _multi = false;
}

bool ButtonController::isSinglePressed() const
{
    return _single;
}

Message ButtonController::update(bool isRelayOn)
{
    _reading = (digitalRead(_pinPanel) || digitalRead(_pinBoard));

    // Момент нажатия
    if (_reading && !_lastReading)
    {
        Serial.println("нажал кнопку");
        _onTime = millis();
    }

    // Момент отпускания
    if (!_reading && _lastReading)
    {
        Serial.println("отпустил");

        if ((millis() - _onTime) > _bounceTimeMs)
        {
            if ((millis() - _lastSwitchTime) >= _doubleTimeMs)
            {
                _lastSwitchTime = millis();
                _single = true;
                Serial.println("- single");
            }
            else
            {
                _lastSwitchTime = millis();
                _single = false;
                _multi = true;
                Serial.println("-- double");
            }
        }
    }
    _lastReading = _reading;

    // Условие включения: двойной клик при выключенном реле
    bool conditionOn = (_multi && !isRelayOn);

    // Условие выключения: одиночный клик при включенном реле (без проверки _reading!)
    bool conditionOff = (_single && isRelayOn);

    if (conditionOn)
    {
        _single = false; // Обязательно false, иначе сработает моментальное выключение
        _multi = false;
        return Message::COMMAND_ON;
    }

    if (conditionOff)
    {
        reset();
        return Message::COMMAND_OFF;
    }

    return Message::NONE;
}
