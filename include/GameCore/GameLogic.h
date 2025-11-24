// include/GameLogic.h
#pragma once

#include <vector>
#include <string>
#include <stack> // <-- Added for undo/redo stack
#include "SaveDefinition.h"

// Enum for stone types
enum class StoneType {
    Empty,
    Black,
    White
};

enum class TerritoryOwner {
    None,
    Black,
    White,
    Neutral
};

// Struct to return the result of a move
struct MoveResult {
    bool success;
    std::string message;
    std::vector<std::pair<int, int>> capturedStones;
    bool gameEnded;
};

// --- NEW: Snapshot struct for Undo/Redo ---
struct GameStateSnapshot {
    std::vector<std::vector<StoneType>> board;
    bool isBlacksTurn;
    std::pair<int, int> koPosition;
    bool lastPlayerPassed;
};

class GameLogic {
public:
    // Constructor receiving board size
    GameLogic(int size);

    void newGame();
    MoveResult attemptMove(int x, int y);
    MoveResult attemptPass();

    // --- NEW: Undo/Redo Methods ---
    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;
    // ------------------------------

    // Getters
    StoneType getStoneAt(int x, int y) const;
    bool isBlacksTurn() const;
    int getBoardSize() const { return m_boardSize; }

    const std::vector<std::vector<StoneType>>& getBoard() const;
    std::vector<std::vector<TerritoryOwner>> calculateTerritory();

    bool saveToFile(const std::string& filePath, const SaveInfo& info, float timeBlack, float timeWhite) const;
    bool loadFromFile(const std::string& filePath, float& timeBlack, float& timeWhite); // Load dữ liệu bàn cờ

private:
    int m_boardSize; // Board size (9, 13, or 19)

    std::vector<std::vector<StoneType>> m_board;
    std::vector<std::vector<StoneType>> m_previousBoard;
    bool m_isBlacksTurn;
    std::pair<int, int> m_koPosition; // Ko prohibition position
    bool m_lastPlayerPassed; // Tracks if the previous move was a pass

    // --- NEW: Undo/Redo Stacks ---
    std::stack<GameStateSnapshot> m_undoStack;
    std::stack<GameStateSnapshot> m_redoStack;

    // --- NEW: Snapshot Helpers ---
    GameStateSnapshot createSnapshot() const;
    void restoreState(const GameStateSnapshot& state);
    // -----------------------------

    // Helper functions
    int findGroupLiberties(int x, int y, StoneType player,
                           std::vector<std::vector<bool>>& visited_stones,
                           std::vector<std::pair<int, int>>& group,
                           std::vector<std::vector<bool>>& visited_liberties);

    void removeGroup(const std::vector<std::pair<int, int>>& group);
    bool isSuicide(int x, int y, StoneType player);
    bool isKo(int x, int y);
    std::vector<std::pair<int, int>> checkAndRemoveCaptures(int placedX, int placedY, StoneType player);
};
