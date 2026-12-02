#include "Barre_LED.h"

Barre_LED::Barre_LED(const int* ledPins, int ledCount)
    : pins(nullptr),
      count(ledCount > 0 ? ledCount : 0),
      colors(nullptr) {
    if (count > 0 && ledPins != nullptr) {
        pins = new int[count];
        colors = new LedColor[count];
        for (int i = 0; i < count; ++i) {
            pins[i] = ledPins[i];
            colors[i] = LedColor::OFF;
        }
    }
}

Barre_LED::~Barre_LED() {
    delete[] pins;
    delete[] colors;
}

void Barre_LED::initialize() {
    for (int i = 0; i < count; ++i) {
        pinMode(pins[i], OUTPUT);
        digitalWrite(pins[i], LOW);
        colors[i] = LedColor::OFF;
    }
}

int Barre_LED::colorToPin(LedColor color) const {
    switch (color) {
        case LedColor::GREEN:  return pins[0];
        case LedColor::ORANGE: return (count > 1) ? pins[1] : pins[0];
        case LedColor::RED:    return (count > 2) ? pins[2] : pins[count - 1];
        case LedColor::OFF:
        default:               return -1;
    }
}

void Barre_LED::setLedColor(int index, LedColor color) {
    if (index < 0 || index >= count) {
        return;
    }

    // Eteint d'abord la broche precedemment activee pour cette LED
    digitalWrite(pins[index], LOW);
    colors[index] = color;

    int targetPin = colorToPin(color);
    if (targetPin >= 0) {
        digitalWrite(targetPin, HIGH);
    }
}

void Barre_LED::setAllColor(LedColor color) {
    for (int i = 0; i < count; ++i) {
        setLedColor(i, color);
    }
}

void Barre_LED::turnOffLed(int index) {
    setLedColor(index, LedColor::OFF);
}

void Barre_LED::turnOffAll() {
    for (int i = 0; i < count; ++i) {
        digitalWrite(pins[i], LOW);
        colors[i] = LedColor::OFF;
    }
}

LedColor Barre_LED::getLedColor(int index) const {
    if (index < 0 || index >= count) {
        return LedColor::OFF;
    }
    return colors[index];
}

int Barre_LED::getCount() const {
    return count;
}