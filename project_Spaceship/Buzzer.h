#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>
#include "Actuator.h"

class Buzzer : public Actuator {

private:

    int pin;

public:

    // Constructor.
    explicit Buzzer(int pin = D1);

    // Initialize the buzzer.
    void initialize() override;

    // Turn the buzzer on and off.
    void Turn_ON();
    void Turn_OFF();

    // Activate the buzzer for a given duration.
    void beep(unsigned int durationMs);

    // Return the pin connected to the buzzer.
    int getPin() const;

    // Destructor.
    ~Buzzer() override = default;
};

#endif