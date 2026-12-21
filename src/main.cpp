#include <Arduino.h>

// кофигурация пинов
#include "config_pins.h"

// системные логика
#include "ButtonController.h"
#include "Timer.h"

// периферия и каналы
#include "Led.h"
#include "Sound.h"
#include "Relay.h"
#include "RelayChannel.h"

Led statusOnLed(indicator::light::RED);    // красный
Led statusOffLed(indicator::light::GREEN); // зеленый
Led baseBoardLed(indicator::light::BASE_BOARD);
Sound buzzer(indicator::sound::BUZZER);

ButtonController buttonController(button::BASE_BOARD, button::CONTROL_PANEL);
Relay relay(relay_module::PIN);
Timer timer;

RelayChannel pumpChannel(relay,
                         statusOnLed,
                         statusOffLed,
                         baseBoardLed,
                         buzzer);

// функция исполнитель. включаеет насос
void handleButton(Message command)
{
  switch (command)
  {
  case Message::COMMAND_OFF:
    pumpChannel.off();
    timer.stop();

    buttonController.reset();

    Serial.println("реле выключено");
    Serial.println("таймер отключен");
    break;

  case Message::COMMAND_ON:
    pumpChannel.on();
    timer.start();

    Serial.println("реле включено");

    Serial.print("таймер запущен. Время: ");
    Serial.print(SetTimer::INTERVAL_MS);
    Serial.println(" мc");
    break;

  case Message::NONE:
    break;
  }
}
// проверка таймера когда реле включено и действие когда время вышло
Message checkTimer()
{
  if (pumpChannel.isOn())
  {
    if (timer.isEnd())
      return Message::COMMAND_OFF;
    else
      return Message::NONE;
  }

  return Message::NONE;
}

// индикация после выключения по таймеру
void indicationAfterOffTimer()
{
  if (timer.isFinished())
  {
    if (!buttonController.isSinglePressed())
      statusOffLed.blink(indicator::light::BLINK_INTERVAL_MS); // мигание
    else
      statusOffLed.on(); // выключение мигания после одного нажатия на кнопку
  }
}

void setup()
{
  Serial.begin(9600);
  delay(300);

  Serial.println("Старт");

  statusOnLed.begin();
  statusOffLed.begin();
  baseBoardLed.begin();
  buzzer.begin();
  relay.begin();
  buttonController.begin();

  // delay(200);

  statusOffLed.on();
  // delay(200);

  buzzer.playStartup();

  Serial.println("setup fin");
}

void loop()
{
  // получение сообщений
  Message timer_signal = checkTimer();
  Message button_signal = buttonController.update(pumpChannel.isOn());

  // выполнение на основе сообщений
  if (button_signal != Message::NONE)
    handleButton(button_signal);
  else if (timer_signal != Message::NONE)
    handleButton(timer_signal);

  indicationAfterOffTimer();
}
