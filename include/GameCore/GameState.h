// include/GameState.h
#pragma once

#include <SFML/Graphics.hpp>

/**
 * @enum GameStateType
 * @brief Defines state IDs for state machine transitions.
 */

enum class GameMode {
    PlayerVsPlayer,
    PlayerVsAI
};

enum class AiDifficulty {
    Easy,
    Medium,
    Hard
};
// -------------------------------



enum class GameStateType
{
    NoChange,  // Continue current state
    Quit,      // Exit the application
    GoBack,    // Signal to close an overlay (pop state)

    // Main States
    MainMenu,
    NewGame,
    SizeSelect, // Screen to select board size
    GamePlay,
    SavedGame,  // Load game menu (future)

    // Signals
    ResetGame,      // Signal to reset the current game
    SaveGameRequest,// Signal to save the game

    // Overlay States
    PauseMenu,
    Settings,
    About
};

/**
 * @class GameState
 * @brief Abstract Base Class for all game states.
 */
class GameState
{
public:
    virtual ~GameState() = default;

    /**
     * @brief Handle input events.
     */
    virtual void handleEvent(sf::Event& event) = 0;

    /**
     * @brief Update state logic.
     * @return The next state to transition to, or NoChange.
     */
    virtual GameStateType update(float deltaTime) = 0;

    /**
     * @brief Render state content.
     */
    virtual void draw() = 0;
};
