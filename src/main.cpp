#include <Arduino.h>

// кофигурация пинов
#include "config_pins.h"

// константы
#include "config_pump.h"

// системные логика
#include "ButtonController.h"
#include "Timer.h"

// периферия и каналы
#include "Led.h"
#include "Sound.h"
#include "Relay.h"
#include "RelayChannel.h"
#include "RmsMeter.h"

// красный светодиод индицирующий включенное сотояние
Led statusOnLedColorRed(indicator::light::RED);

// зеленый светодиод индицирующий выключенное сотояние
Led statusOffLedColorGreen(indicator::light::GREEN);

// светодиод на плате индицирующий включенное состояние
Led baseBoardLed(indicator::light::BASE_BOARD);

// баззер индицирущий включения/ выключения и включение самой платы к питаваию
Sound buzzer(indicator::sound::BUZZER);

// контроллер кнопок для управления платой
ButtonController buttonController(button::BASE_BOARD, button::CONTROL_PANEL);

// реле, включающее насос
Relay relay(relay_module::PIN);

// таймер, отвечающий за отключение реле после включения
Timer timer(SetTimer::INTERVAL_MS);

// таймер, задающий паузу для датчика тока
Timer currentSensorTimer(set_measurement::PAUSE_MS);

// управление индикацией и реле
RelayChannel pumpChannel(relay,
                         statusOnLedColorRed,
                         statusOffLedColorGreen,
                         baseBoardLed,
                         buzzer);

// датчик тока
RmsMeter currentSensor(sensor::property::PIN);

/**
 * @brief Обрабатывает входящие сообщения от других функций
 * и выполняет соответсвующие дествия
 *
 * Используется как единая точка входа
 * для модулей системы
 * @param msg Код сообщения.

 * Допустимые значения:
 * @param COMMAND_OFF  остановка,
 * @param COMMAND_ON запуск,
 * @param NONE  пустая команда
 * */
void handleButton(Message msg)
{
  switch (msg)
  {
  case Message::COMMAND_OFF:
    pumpChannel.off();
    timer.stop();
    currentSensorTimer.stop();
    currentSensor.doneReset();

    buttonController.reset();

    Serial.println("реле выключено");
    Serial.println("таймер отключен");
    break;

  case Message::COMMAND_ON:
    pumpChannel.on();
    timer.start();
    currentSensorTimer.start();

    Serial.println("реле включено");

    Serial.print("таймер запущен. Время: ");
    Serial.print(SetTimer::INTERVAL_MS);
    Serial.println(" мc");
    break;

  case Message::NONE:
    break;
  }
}

/**  @brief проверка таймера когда реле включено и действие когда время вышло
 * @return  COMMAND_OFF - если таймер закончился,
 * NONE - если таймер работает
 */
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
      statusOffLedColorGreen.blink(indicator::light::BLINK_INTERVAL_MS); // мигание
    else
      statusOffLedColorGreen.on(); // выключение мигания после одного нажатия на кнопку
  }
}

void setup()
{
  Serial.begin(9600);
  delay(300);

  Serial.println("Старт");

  statusOnLedColorRed.begin();
  statusOffLedColorGreen.begin();
  baseBoardLed.begin();
  buzzer.begin();
  relay.begin();
  buttonController.begin();
  currentSensor.begin();

  statusOffLedColorGreen.on();

  buzzer.playStartup();

  Serial.println("setup fin");
}

/// @brief управление насосом на основе сообщений от кнопок и таймера
/// @param butMessage сообщение от нажатия кнопок
/// @param timerMessage сообщение от таймера
void control_pump(Message btn,
                  Message tmr,
                  Message currentSens)
{
  // выполнение на основе сообщений
  // действие по нажатию кнопок
  if (btn != Message::NONE)
    handleButton(btn);

  // действие по таймеру
  else if (tmr != Message::NONE)
    handleButton(tmr);

  // действие по датчику тока
  else if (currentSens != Message::NONE)
    handleButton(currentSens);
}

/// @brief проверка тока потрбления после запуска насоса после паузы
/// @return Message
Message checkCurrentAfterStartPump()
{
  // вход в измерение тока для одгого раза за сессию "вкл-выкл"
  if (pumpChannel.isOn())
  {
    // измерение когда пройдет пауза при условии что измерения не было
    if (currentSensorTimer.isEnd() &&
        !currentSensor.isCalculate())
    {
      Message msg =
          currentSensor.getAmper() >
                  pump_current::normal
              ? Message::COMMAND_OFF
              : Message::NONE;

      return msg;
    }
    else
      return Message::NONE;
  }
  else
    return Message::NONE;
}

void loop()
{
  control_pump(buttonController.update(pumpChannel.isOn()),
               checkTimer(),
               checkCurrentAfterStartPump());

  indicationAfterOffTimer();
}
