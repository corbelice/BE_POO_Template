
#include "Application.h"
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "secrets.h"

// ==========================================
// CONSTRUCTOR AND DESTRUCTOR
// ==========================================

// Initialize the sensors and actuators.
Application::Application()
    : pot(A0, 1023.0f),
      button(D5),
      buz(D6),
      server(80),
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

    Serial.println("PotentiometerSensor initialized on A0");
    Serial.println("Buzzer initialized on D6");
    Serial.println("ButtonSensor initialized on D5");

    screen.initialize();
    screen.displayText("Space Survival", "System online");

    // Configure and connect to the WiFi network.
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long wifiStartTime = millis();

    // Wait until the WiFi connection is established.
    while ((WiFi.status() != WL_CONNECTED) &&
           (millis() - wifiStartTime < 15000)) {

        delay(500);
        Serial.print(".");
    }

    // Check whether the connection was successful.
    if (WiFi.status() == WL_CONNECTED) {

        // Retrieve the IP address as a string.
        String IP = WiFi.localIP().toString();

        // Display the IP address on the LCD.
        screen.displayText("IP address:", IP.c_str());

        // Display connection information.
        Serial.println("WiFi connected!");
        Serial.print("IP address: ");
        Serial.println(IP);

        // Register the game state route.
        server.on("/state", HTTP_GET, [this]() {
            handleState();
        });

        // Start the HTTP server.
        server.begin();
        Serial.println("HTTP server started!");

    } else {

        // Continue without a WiFi connection.
        Serial.println("WiFi connection failed!");
        screen.displayText("WiFi failed", "Offline mode");
    }

    // Start the game.
    game.start(millis());
}

// ==========================================
// APPLICATION LOOP
// ==========================================

void Application::run(void) {

    // Handle incoming HTTP requests.
    server.handleClient();

    // Get the current time in milliseconds.
    unsigned long now = millis();

    // ==========================================
    // SENSOR MANAGEMENT
    // ==========================================

    // Read the normalized potentiometer value.
    float pct = pot.read();

    // Update the button state and apply debouncing.
    button.update(now);

    // Read the debounced button state.
    bool buttonPressed = button.isPressed();

    // Detect a new button press.
    bool newPress = button.wasPressed();

    // ==========================================
    // GAME MANAGEMENT
    // ==========================================

    // Update the game while it is running.
    if (game.isRunning()) {

        // Repair the electrical failure on a new button press.
        if (newPress && game.getSpaceship().hasElectricalFailure()) {

            game.getSpaceship().repairElectricalFailure();

            Serial.println("Electrical failure repaired!");
        }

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

    // ==========================================
    // SERIAL MONITOR AND ACTUATOR TEST
    // ==========================================

    // Display the game state every 300 ms
    // while the game is running.
    if (game.isRunning() && now - lastPrintTime >= 300) {

        lastPrintTime = now;

        // Read the raw analog value.
        int raw = pot.readRaw();

        // Display potentiometer values.
        Serial.print("Raw: ");
        Serial.print(raw);
        Serial.print(" | Percentage: ");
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

        // Display the debounced button state.
        Serial.print(" | Button: ");
        Serial.print(buttonPressed ? "PRESSED" : "RELEASED");

        // Display the electrical failure state.
        Serial.print(" | Electrical failure: ");
        Serial.print(
            game.getSpaceship().hasElectricalFailure()
            ? "YES" : "NO"
        );

        // Display remaining time in seconds.
        Serial.print(" | Time: ");
        Serial.print(game.getRemainingTime() / 1000.0f, 1);
        Serial.println(" s");
    }
}

// ==========================================
// HTTP REQUEST MANAGEMENT
// ==========================================

// Build the current game state as a JSON object.
void Application::handleState() {

    // Start the JSON object.
    String json = "{";

    // Add the spaceship energy.
    json += "\"energy\":";
    json += String(game.getSpaceship().getEnergy());
    json += ",";

    // Add the spaceship temperature.
    json += "\"temperature\":";
    json += String(game.getSpaceship().getTemperature());
    json += ",";

    // Add the spaceship integrity.
    json += "\"integrity\":";
    json += String(game.getSpaceship().getIntegrity());
    json += ",";

    // Add the spaceship oxygen.
    json += "\"oxygen\":";
    json += String(game.getSpaceship().getOxygen());
    json += ",";

    // Add the reactor power.
    json += "\"reactorPower\":";
    json += String(game.getSpaceship().getReactorPower());
    json += ",";

    // Add the electrical failure state.
    json += "\"electricalFailure\":";
    json += (game.getSpaceship().hasElectricalFailure() ? "true" : "false");
    json += ",";

    // Add the game state.
    json += "\"gameState\":";
    switch (game.getState()) {

    case GameState::Idle:
        json += "\"idle\"";
        break;

    case GameState::Running:
        json += "\"running\"";
        break;

    case GameState::Victory:
        json += "\"victory\"";
        break;

    case GameState::Defeat:
        json += "\"defeat\"";
        break;
    }

    json += ","; // Separate the JSON fields.
    
    // Add the remaining time.
    json += "\"remainingTime\":";
    json += String(game.getRemainingTime()/ 1000.0f);
    
    // Close the JSON object.
    json += "}";

    server.send(200, "application/json", json);
}


