#include <Arduino.h>

#include "config_pins.h"
#include "Timer.h"
#include "Led.h"
#include "Relay.h"
#include "Sound.h"

Led statusOnLed(indicator::light::RED);    // красный
Led statusOffLed(indicator::light::GREEN); // зеленый
Led baseBoardLed(indicator::light::BASE_BOARD);
Sound sound(indicator::sound::BUZZER);
Relay relay(relay_module::PIN);
Timer timer;

class RelayChannel
{
private:
  Relay &_relay;  // ссылка на существующее реле
  Led &_redLed;   // ссылка на существующий красный светодиод
  Led &_greenLed; // ссылка на существующий зеленый светодиод
  Led &_baseLed;  // ссылка  на существующий  светодиод главной платы
  Sound &_beep;   // ссылка на баззер

public:
  RelayChannel(Relay &relay,
               Led &redLed,
               Led &greenLed,
               Led &baseLed,
               Sound &beep) : _relay(relay),
                              _redLed(redLed),
                              _greenLed(greenLed),
                              _baseLed(baseLed),
                              _beep(beep) {}

  void on()
  {
    _redLed.on();
    _greenLed.off();
    _baseLed.on();

    _beep.playStart(2);

    _relay.on();
  }

  void off()
  {
    _redLed.off();
    _greenLed.on();
    _baseLed.off();
    _beep.playStart(3);

    _relay.off();
  }

  void toggle()
  {
    isOn() ? off() : on();
  }

  bool isOn() const
  {
    return _relay.isOn();
  }
};

RelayChannel pumpChannel(relay,
                         statusOnLed,
                         statusOffLed,
                         baseBoardLed,
                         sound);

// функция читающая состояние кнопки и возвращяющая значения для передачи в функцию исполнителя
Message getSignalSwitch()
{
  StateSwitch.reading = (digitalRead(button::CONTROL_PANEL) ||
                         digitalRead(button::BASE_BOARD));

  // нажал и последнее_состояние
  if (StateSwitch.reading &&
      !StateSwitch.last_reading)
  {
    Serial.println("нажал кнопку");
    StateSwitch.on_time = millis(); // делаем ометку времени когда нажалось
  }

  // отпустил и теперь отпущена_кнока и состояние Нажал есть
  if (!StateSwitch.reading &&
      StateSwitch.last_reading)
  {
    Serial.println("отпустил");

    // находим разницу между сейчас и пенрвым нажатием
    // если нажатие болше BOUNCE_TIME_MS, то
    if (
        (millis() - StateSwitch.on_time) >
        button::duration::BOUNCE_TIME_MS)
    {
      // если разница между сейчас и позледним нажатием больше ОКНА ДВОЙНОГО НАЖАТИЯ, то
      if (
          (millis() - StateSwitch.last_swith_time) >=
          button::duration::DOUBLE_TIME_MS)
      {
        // module Single
        // запоминаем когда это было
        StateSwitch.last_swith_time = millis();
        StateSwitch.single = true;

        Serial.println("- single");
      }
      else // если между сейчас и последним нажатием прошло меньше времени, то
      {    // module Double
        // запоминаем когда это было
        StateSwitch.last_swith_time = millis();
        StateSwitch.single = false;
        StateSwitch.multi = true;

        Serial.println("-- double");
      }
    }
  }
  StateSwitch.last_reading = StateSwitch.reading;

  // включение
  bool condition_on = (StateSwitch.multi && !relay.isOn());
  // ВЫКЛ
  bool condition_off = (StateSwitch.single &&
                        relay.isOn() &&
                        StateSwitch.reading);

  if (condition_on)
  {
    StateSwitch.single = true;
    StateSwitch.multi = false;
    // StateSwitch.FAST_OFF = true;

    return Message::COMMAND_ON;
  }

  if (condition_off)
  {
    StateSwitch.single = false;
    StateSwitch.multi = false;

    return Message::COMMAND_OFF;
  }

  return Message::NONE;
}

// функция исполнитель. включаеет насос
void handleButton(Message command)
{
  switch (command)
  {
  case Message::COMMAND_OFF:
    pumpChannel.off();
    timer.stop();

    StateSwitch.single = false;
    StateSwitch.multi = false;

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

void setup()
{
  Serial.begin(9600);
  delay(1000);

  statusOnLed.begin();
  statusOffLed.begin();
  baseBoardLed.begin();
  sound.begin();
  relay.begin();

  statusOffLed.on();

  pinMode(button::BASE_BOARD, INPUT);
  pinMode(button::CONTROL_PANEL, INPUT);

  sound.playStartup();
  delay(1000);
}

// индикация после выключения по таймеру
void indicationAfterOffTimer()
{
  if (timer.isFinished())
  {
    if (!StateSwitch.single)
      statusOffLed.blink(indicator::light::BLINK_INTERVAL_MS); // мигание
    else
      statusOffLed.on(); // выключение мигания после одного нажатия на кнопку
  }
}

void loop()
{
  // получение сообщений
  Message timer_signal = checkTimer();
  Message button_signal = getSignalSwitch();

  // выполнение на основе сообщений
  if (button_signal != Message::NONE ||
      timer_signal != Message::NONE)
  {
    handleButton(button_signal);
    handleButton(timer_signal);
  }

  indicationAfterOffTimer();
}
