#include "Application.h"

// Create the main application object.
Application app;

// Executed once when the microcontroller starts.
void setup() {
    app.init();
}

// Executed continuously after setup().
void loop() {
    app.run();
}