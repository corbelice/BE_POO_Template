#ifndef BUTTONSENSOR_H
#define BUTTONSENSOR_H

#include <Arduino.h>
#include "Sensor.h"

class ButtonSensor : public Sensor {

private:

    // Digital pin connected to the button.
    int pin;

public:

    // Constructor.
    explicit ButtonSensor(int pin);

    // Initialize the digital input.
    void initialize() override;

    // Read the button state.
    float read() override;

    // Check whether the button is pressed.
    bool isPressed() const;

    // Destructor.
    ~ButtonSensor() override = default;
};

#endif