#include "ButtonSensor.h"

ButtonSensor::ButtonSensor(int pin)
    : pin(pin) {
}

void ButtonSensor::initialize() {
    pinMode(pin, INPUT);
}

bool ButtonSensor::isPressed() const {
    return digitalRead(pin) == HIGH;
}

float ButtonSensor::read() {
    return isPressed() ? 1.0f : 0.0f;
}