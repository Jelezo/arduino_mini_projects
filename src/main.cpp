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

/**
 * @brief Проверка таймера когда реле включено и действие когда время вышло
 *
 * Отслеживанет истеченеие заданного интервала.
 * Если время вышло, формирует команду на отключение нагрузки.
 *
 * @retval  COMMAND_OFF - Время вышло. Требуется отключение реле
 * @retval NONE  - таймер продолжает отсчет
 */
Message checkTimer()
{
  return (pumpChannel.isOn() &&
          timer.isEnd())
             ? Message::COMMAND_OFF
             : Message::NONE;
}

// индикация после выключения по таймеру
void indicationAfterOffTimer()
{
  timer.isFinished() && !buttonController.isSinglePressed()
      ? statusOffLedColorGreen.blink(indicator::light::BLINK_INTERVAL_MS)
      : statusOffLedColorGreen.on();
}

/// @brief управление насосом на основе сообщений от кнопок и таймера
/// @param butMessage сообщение от нажатия кнопок
/// @param timerMessage сообщение от таймера
void pumpController(Message btn,
                    Message tmr,
                    Message currentSens)
{

  Message msgNone = Message::NONE;

  // выполнение на основе сообщений
  // действие по нажатию кнопок

  if (btn != msgNone)
    handleButton(btn);

  // действие по таймеру
  else if (tmr != msgNone)
    handleButton(tmr);

  // действие по датчику тока
  else if (currentSens != msgNone)
    handleButton(currentSens);
}

/// @brief проверка тока потрбления после запуска насоса после паузы
Message checkCurrentAfterStartPump()
{
  // вход в измерение тока для одгого раза за сессию "вкл-выкл"
  // измерение, когда пройдет пауза при условии что измерения не было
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

void loop()
{
  pumpController(buttonController.update(pumpChannel.isOn()),
                 checkTimer(),
                 checkCurrentAfterStartPump());

  indicationAfterOffTimer();
}
