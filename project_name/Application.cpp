#include "Application.h"
#include <Arduino.h>

// ==========================================
// CONSTRUCTOR AND DESTRUCTOR
// ==========================================

// Initializes the potentiometer on analog pin A0.
Application::Application()
    : pot(A0, 1023.0f),
      button(D5),
      buz(D12),
      lastPrintTime(0) {
}

Application::~Application() {
}

// ==========================================
// INITIALIZATION
// ==========================================

void Application::init(void) {

    // Initialize serial communication.
    Serial.begin(115200);

    // Initialize the sensors.
    pot.initialize();
    button.initialize();

    // Initialize the actuators.
    buz.initialize();

    Serial.println("PotentiometerSensor initialise sur A0");
    Serial.println("Buzzer initialise sur 12C");
    Serial.println("ButtonSensor initialise sur D5");

    // Start the game.
    game.start(millis());
    
}

// ==========================================
// APPLICATION LOOP
// ==========================================

void Application::run(void) {

    // Get the current time in milliseconds.
    unsigned long now = millis();

    // Test des capteurs et actionneurs

    // Read the normalized potentiometer value.
    float pct = pot.read();
    // Read the button value.
    bool buttonPressed = button.isPressed();

    // Update the game while it is running.
    if (game.isRunning()) {

        // Set the reactor power using the potentiometer.
        game.getSpaceship().setReactorPower(pct);

        // Update the spaceship and game state.
        game.update(now);
        
        // Display the final game result.
        if (game.getState() == GameState::Victory) {

            Serial.println("VICTORY!");

        } else if (game.getState() == GameState::Defeat) {

            Serial.println("DEFEAT!");
        }
    }

    // Display the game state every 300 ms while the game is running.
    if (game.isRunning() && now - lastPrintTime >= 300) {

    lastPrintTime = now;

    buz.beep(50); // Beep for 50 milliseconds to indicate the game is running.

    // Read the raw analog value.
    int raw = pot.readRaw();

    // Display potentiometer values.
    Serial.print("Brut: ");
    Serial.print(raw);
    Serial.print(" | Pourcentage: ");
    Serial.print(pct, 1);
    Serial.print(" %");

    // Display spaceship energy.
    Serial.print(" | Energy: ");
    Serial.print(game.getSpaceship().getEnergy(), 1);
    Serial.print(" %");

    // Display spaceship temperature.
    Serial.print(" | Temperature: ");
    Serial.print(game.getSpaceship().getTemperature(), 1);
    Serial.print(" C");

    // Display spaceship integrity.
    Serial.print(" | Integrity: ");
    Serial.print(game.getSpaceship().getIntegrity(), 1);
    Serial.print(" %");

    // Display spaceship oxygen.
    Serial.print(" | Oxygen: ");
    Serial.print(game.getSpaceship().getOxygen(), 1);
    Serial.print(" %");

    // Display button state.
    Serial.print(" | Button: ");
    Serial.print(buttonPressed ? "PRESSED" : "RELEASED");

    // Display remaining time in seconds.
    Serial.print(" | Time: ");
    Serial.print(game.getRemainingTime() / 1000.0f, 1);
    Serial.println(" s");

    
}
}
