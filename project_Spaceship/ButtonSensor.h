#ifndef BUTTONSENSOR_H
#define BUTTONSENSOR_H

#include <Arduino.h>
#include "Sensor.h"

class ButtonSensor : public Sensor {

private:

    // Digital pin connected to the button.
    int pin;

    // Last raw state read from the digital input.
    bool lastRawState;

    // Stable button state after debouncing.
    bool stableState;

    // Time of the last raw state change.
    unsigned long lastDebounceTime;

    // Minimum time required to validate a state change (ms).
    const unsigned long debounceDelay = 30;

    // Indicates whether a new press has been detected.
    bool pressDetected;

public:

    // Constructor.
    explicit ButtonSensor(int pin);

    // Initialize the digital input.
    void initialize() override;

    // Read the button state.
    float read() override;

    // Check whether the button is pressed.
    bool isPressed() const;

    // Update the button state, filter mechanical bouncing
    // and detect a new press (rising edge).
    void update(unsigned long currentTime);

    // Return true if a new press has been detected.
    // Clear the press event after reading it.
    bool wasPressed();

    // Destructor.
    ~ButtonSensor() override = default;
};

#endif