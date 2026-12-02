#include "Buzzer.h"
#include <Arduino.h>

Buzzer::Buzzer(int pin)
    : pin(pin) {
}

void Buzzer::initialize() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void Buzzer::Turn_ON() {
    digitalWrite(pin, HIGH);
}

void Buzzer::Turn_OFF() {
    digitalWrite(pin, LOW);
}

void Buzzer::beep(unsigned int durationMs) {
    Turn_ON();
    delay(durationMs);
    Turn_OFF();
}

int Buzzer::getPin() const {
    return pin;
}