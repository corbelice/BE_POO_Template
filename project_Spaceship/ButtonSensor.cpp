#include "ButtonSensor.h"

ButtonSensor::ButtonSensor(int pin)
    : pin(pin) {
}

void ButtonSensor::initialize() {

    // Configure the button pin as an input.
    pinMode(pin, INPUT);

    // Read the initial physical state of the button.
    lastRawState = (digitalRead(pin) == HIGH);

    // Initialize the stable state.
    stableState = lastRawState;

    // Initialize the debounce timer.
    lastDebounceTime = millis();

    // No new press has been detected yet.
    pressDetected = false;
}

bool ButtonSensor::isPressed() const {
    return digitalRead(pin) == HIGH;
}

float ButtonSensor::read() {
    return isPressed() ? 1.0f : 0.0f;
}

void ButtonSensor::update(unsigned long currentTime) {

    // Read the current raw button state.
    bool rawState = (digitalRead(pin) == HIGH);

    // Reset the debounce timer if the raw state changes.
    if (rawState != lastRawState) {

        lastDebounceTime = currentTime;
        lastRawState = rawState;
    }

    // Validate the new state after the debounce delay.
    if (currentTime - lastDebounceTime >= debounceDelay) {

        if (rawState != stableState) {

            stableState = rawState;

            // Detect a rising edge (new button press).
            if (stableState) {

                pressDetected = true;
            }
        }
    }
}
bool ButtonSensor::wasPressed() {

    // Save the detected press event.
    bool pressed = pressDetected;

    // Clear the press event.
    pressDetected = false;

    // Return the saved event.
    return pressed;
}