#include "Application.h"
#include <Arduino.h>

// ==========================================
// CONSTRUCTOR AND DESTRUCTOR
// ==========================================

// Initializes the potentiometer on analog pin A0.
Application::Application()
    : pot(A0, 1023.0f), lastPrintTime(0) {
}

Application::~Application() {
}

// ==========================================
// INITIALIZATION
// ==========================================

void Application::init(void) {

    // Initialize serial communication.
    Serial.begin(115200);

    // Initialize the potentiometer.
    pot.initialize();

    Serial.println("PotentiometerSensor initialise sur A0");
}

// ==========================================
// APPLICATION LOOP
// ==========================================

void Application::run(void) {

    // Get the current time in milliseconds.
    unsigned long now = millis();

    // Display the potentiometer values every 300 ms.
    if (now - lastPrintTime >= 300) {

        lastPrintTime = now;

        // Read the raw analog value.
        int raw = pot.readRaw();

        // Read the normalized percentage.
        float pct = pot.read();

        // Display the values in the serial monitor.
        Serial.print("Brut: ");
        Serial.print(raw);
        Serial.print(" | Pourcentage: ");
        Serial.print(pct, 1);
        Serial.println(" %");
    }
}