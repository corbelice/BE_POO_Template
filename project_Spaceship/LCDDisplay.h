#ifndef LCDDISPLAY_H
#define LCDDISPLAY_H

#include <Arduino.h>
#include <Wire.h>
#include "Actuator.h"
#include "rgb_lcd.h"

class LCDDisplay : public Actuator {

private:

    // LCD object used to control the physical screen.
    rgb_lcd lcd;

public:

    // Constructor.
    LCDDisplay();

    // Initialize the LCD screen and I2C communication.
    void initialize() override;

    // Display text on the two lines of the LCD.
    void displayText(const char* line1, const char* line2);

    // Clear the LCD screen.
    void clear();

    // Destructor.
    ~LCDDisplay() override = default;
};

#endif