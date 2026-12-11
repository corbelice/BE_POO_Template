
#include "Game.h"
#include <cstdlib>

// ==========================================
// CONSTRUCTOR
// ==========================================

Game::Game() : state(GameState::Idle),
               startTime(0),
               elapsedTime(0),
               lastUpdateTime(0),
               lastIncidentTime(0) {
}

// ==========================================
// GAME CONTROL
// ==========================================

// Starts a new game and resets the timer.

void Game::start(unsigned long currentTime) {

    spaceship.reset();
    state = GameState::Running;
    startTime = currentTime;
    elapsedTime = 0;

    // Initialize the time of the last update.
    lastUpdateTime = currentTime;

    // Initialize the time of the last incident check.
    lastIncidentTime = currentTime;
}


// Updates the game state and the timer.

void Game::update(unsigned long currentTime) {

    // Do nothing if the game is not running.
    if (state != GameState::Running) {
        return;
    }

    // Calculate the total elapsed game time.
    elapsedTime = currentTime - startTime;

    // Calculate the time since the previous update,
    // without exceeding the game duration.
    unsigned long deltaTime = currentTime - lastUpdateTime;

    if (elapsedTime > duration) {
        deltaTime -= elapsedTime - duration;
        elapsedTime = duration;
    }

    // Convert milliseconds into seconds.
    float deltaSeconds = deltaTime / 1000.0f;

    // Store the current time for the next update.
    lastUpdateTime = currentTime;

    // ==========================================
    // ENERGY MANAGEMENT
    // ==========================================

    // Calculate the energy produced per second by the reactor.
    float energyProduction = (spaceship.getReactorPower()*maxEnergyProduction) / 100.0f;

    // Disable energy production during an electrical failure.
    if (spaceship.hasElectricalFailure()) {
        energyProduction = 0.0f;
    }

    // Calculate and update the spaceship energy.
    spaceship.setEnergy(
        spaceship.getEnergy()
        + (energyProduction - energyConsumption) * deltaSeconds
    );

    // ==========================================
    // TEMPERATURE MANAGEMENT
    // ==========================================

    // Calculate the temperature variation per second.
    float temperatureVariation =
        0.04f * spaceship.getReactorPower() - 2.0f;

    // Update the reactor temperature.
    spaceship.setTemperature(
        spaceship.getTemperature() + temperatureVariation * deltaSeconds
    );

    // ==========================================
    // INTEGRITY MANAGEMENT
    // ==========================================

    // Damage the spaceship during critical overheating.
    if (spaceship.getTemperature() >= criticalThreshold) {

        spaceship.setIntegrity(
            spaceship.getIntegrity() - integrityLossRate * deltaSeconds
        );
    }

    // ==========================================
    // OXYGEN MANAGEMENT
    // ==========================================

    // Disable energy production during an electrical failure.
    if (spaceship.hasElectricalFailure()) {

        spaceship.setOxygen(
            spaceship.getOxygen() - oxygenLossRate* deltaSeconds
        );

    } else {

        spaceship.setOxygen(
            spaceship.getOxygen() + oxygenRecoveryRate* deltaSeconds
        );
    }

    // ==========================================
    // RANDOM INCIDENT MANAGEMENT
    // ==========================================

    // Check for a random incident every 10 seconds.
    // Do not trigger an incident if the game is ending.
    if (elapsedTime < duration &&
        spaceship.isOperational() &&
        currentTime - lastIncidentTime >= incidentInterval) {

        // Update the time of the last incident check.
        lastIncidentTime = currentTime;

        // Only trigger a failure if none is already active.
        if (!spaceship.hasElectricalFailure()) {

            // Generate a random number between 0 and 99.
            int randomValue = std::rand() % 100;

            // Trigger an electrical failure with a 30% probability.
            if (randomValue < failureProbability) {

                spaceship.triggerElectricalFailure();
            }
        }
    }

    // ==========================================
    // END OF THE GAME
    // ==========================================

    // Defeat if the spaceship is no longer operational.
    if (!spaceship.isOperational()) {

        state = GameState::Defeat;
    }

    // Victory if the spaceship survives until the time limit.
    else if (elapsedTime >= duration) {

        state = GameState::Victory;
    }

} // End of update().


// Stops the current game manually.

void Game::stop() {

    state = GameState::Idle;
}


// ==========================================
// GETTERS
// ==========================================

// Returns whether the game is running.

bool Game::isRunning() const {

    return state == GameState::Running;
}

// Returns the current game state.

GameState Game::getState() const {

    return state;
}

// Returns the remaining time in milliseconds.

unsigned long Game::getRemainingTime() const {

    return duration - elapsedTime;
}

// Returns whether the reactor is overheating.

bool Game::isOverheating() const {

    return spaceship.getTemperature() >= overheatThreshold;
}

// Returns a reference to the original spaceship.

Spaceship& Game::getSpaceship() {

    return spaceship;
}
