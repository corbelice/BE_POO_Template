#ifndef BARRE_LED_H
#define BARRE_LED_H

#include <Arduino.h>
#include "Actuator.h"

enum class LedColor {
    OFF,
    GREEN,
    ORANGE,
    RED
};

class Barre_LED : public Actuator {
private:
    int* pins;
    int count;
    LedColor* colors;

    int colorToPin(LedColor color) const;

public:
    Barre_LED(const int* ledPins, int ledCount);

    void initialize() override;
    void setLedColor(int index, LedColor color);
    void setAllColor(LedColor color);
    void turnOffLed(int index);
    void turnOffAll();
    LedColor getLedColor(int index) const;
    int getCount() const;

    ~Barre_LED() override;
};

#endif // BARRE_LED_H