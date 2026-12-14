#ifndef APPLICATION_H_
#define APPLICATION_H_

#include "PotentiometerSensor.h"
#include "ButtonSensor.h"
#include "Buzzer.h"
#include "Game.h"
#include "LCDDisplay.h"

#include <ESP8266WebServer.h>

class Application {

private:

    // Potentiometer used to control the reactor power.
    PotentiometerSensor pot;

    // Push button used to repair electrical failures.
    ButtonSensor button;
    
    // Buzzer used to signal failures.
    Buzzer buz;
    // Screen to rpint thr ip address.
    LCDDisplay screen;

    ESP8266WebServer server;

    // Time of the previous serial display.
    unsigned long lastPrintTime;

    // Main game engine.
    Game game;

    // Send the current game state to the web browser.
    void handleState();

public:

    // Constructor.
    Application();

    // Destructor.
    ~Application();

    // Initializes the application and its components.
    void init(void);

    // Runs the application.
    void run(void);
};

#endif