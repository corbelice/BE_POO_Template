#include "LCDDisplay.h"
#include <Arduino.h>

// Constructor.
LCDDisplay::LCDDisplay() {
}

// Initialize the LCD screen.
void LCDDisplay::initialize() {
    Wire.begin(D2, D1); // SDA, SCL.
    lcd.begin(16, 2);  // 16 columns, 2 lines.
}

// Clear the LCD screen.
void LCDDisplay::clear() {
    lcd.clear();
}

// Display text on both lines.
void LCDDisplay::displayText(const char* line1, const char* line2) {
    lcd.clear();

    // Display the first line.
    lcd.setCursor(0, 0);
    lcd.print(line1);

    // Display the second line.
    lcd.setCursor(0, 1);
    lcd.print(line2);
}