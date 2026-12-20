#include "RelayChannel.h"

RelayChannel::RelayChannel(Relay &relay,
                           Led &redLed,
                           Led &greenLed,
                           Led &baseLed,
                           Sound &beep) : _relay(relay),
                                          _redLed(redLed),
                                          _greenLed(greenLed),
                                          _baseLed(baseLed),
                                          _beep(beep) {}

void RelayChannel::on()
{
    _redLed.on();
    _greenLed.off();
    _baseLed.on();

    _beep.playStart(2);

    _relay.on();
}

void RelayChannel::off()
{
    _redLed.off();
    _greenLed.on();
    _baseLed.off();
    _beep.playStart(3);

    _relay.off();
}

void RelayChannel::toggle()
{
    isOn() ? off() : on();
}

bool RelayChannel::isOn() const
{
    return _relay.isOn();
}