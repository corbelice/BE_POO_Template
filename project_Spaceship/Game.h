#ifndef GAME_H
#define GAME_H

#include "Spaceship.h"

// Possible game states.
    enum class GameState {
        Idle,
        Running,
        Victory,
        Defeat
    };

class Game {

private:

    // Spaceship controlled by the player.
    Spaceship spaceship;

    // Current state of the game.
    GameState state;

    // Game duration: 2 minutes in milliseconds.
    const unsigned long duration = 120000;

    // Time at which the game started.
    unsigned long startTime;

    // Time elapsed since the game started.
    unsigned long elapsedTime;

    // Energy consumption per second.
    const float energyConsumption = 2.0f;

    // Maximum energy production per second.
    const float maxEnergyProduction = 4.0f;

    // Temperature threshold for triggering an overheating alarm.
    const float overheatThreshold = 60.0f;

    // Temperature threshold for damaging the spaceship.
    const float criticalThreshold = 75.0f;  

    // Time of the previous game update.
    unsigned long lastUpdateTime;

    // Integrity loss per second during critical overheating.
    const float integrityLossRate = 5.0f;

    // Time between two incident checks (10 seconds).
    const unsigned long incidentInterval = 10000;

    // Probability of an electrical failure (30%).
    const int failureProbability = 30;

    // Time of the previous incident check.
    unsigned long lastIncidentTime;

    // Oxygen recovery rate per second.
    const float oxygenRecoveryRate = 1.0f;

    // Oxygen loss rate per second.
    const float oxygenLossRate = 4.0f;

public:
    // Constructor.
    Game();

    // Starts the game.
    void start(unsigned long currentTime);

    // Updates the game state.
    void update(unsigned long currentTime);
    // Stops the game.
    void stop();

    // Returns the game status.
    bool isRunning() const;

    // Returns the remaining time in milliseconds.
    unsigned long getRemainingTime() const;

    // Returns a reference to the spaceship.
    Spaceship& getSpaceship();

    // Returns whether the reactor is overheating.
    bool isOverheating() const;

    // Returns the current game state.
    GameState getState() const;
};

#endif
