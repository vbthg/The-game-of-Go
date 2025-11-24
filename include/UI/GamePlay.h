// include/GamePlay.h
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System/Clock.hpp>
#include <memory>
#include <vector>
#include <stack> // <-- Cần cho Undo/Redo

#include "GameState.h"
#include "GameLogic.h"
#include "ResourceManager.h"
#include "Button.h"
#include "HistoryList.h"
#include "Timeline.h"
#include "BoardBreathEffect.h"
#include "SaveDefinition.h" // <-- Cần cho Save/Load info
#include "ScoringOverlay.h"

// Struct để lưu dữ liệu UI phục vụ Redo
struct UIActionSnapshot {
    bool isBlack;
    std::string notation; // Ví dụ: "K10"
    float thinkingTime;   // Ví dụ: 1.5s
};

class GamePlay : public GameState {
public:
    /**
     * @brief Hàm khởi tạo nhận đầy đủ thông tin cài đặt.
     */
    GamePlay(sf::RenderWindow& window, int boardSize, GameMode mode, AiDifficulty difficulty);
    virtual ~GamePlay() = default;

    virtual void handleEvent(sf::Event& event) override;
    virtual GameStateType update(float deltaTime) override;
    virtual void draw() override;

    // --- Các hàm Public để Game.cpp gọi ---
    void performSaveGame(int slotIndex);
    void performLoadGame(const std::string& filePath);

private:
    // --- Xử lý Input (Callbacks) ---
    void onBoardClick(int mouseX, int mouseY);
    void onPauseClick();
    void onPassClick();
    void onUndoClick(); // Nút Undo
    void onRedoClick(); // Nút Redo

    // --- Logic & AI ---
    void handleAiTurn();

    // --- Helper ---
    void drawStones();
    sf::Vector2i getBoardCoordsFromMouse(int mouseX, int mouseY);
    std::string convertCoordsToNotation(int x, int y);

    // --- Helper Save/Load ---
    void saveThumbnail(const std::string& filename);
    std::string getCurrentTimestamp();


    void finalizeScore(); // <--- THÊM HÀM NÀY

    // --- Thành viên chính ---
    sf::RenderWindow& m_window;
    GameStateType m_requestedState;

    GameLogic m_logic;
    int m_boardSize;
    GameMode m_mode;
    AiDifficulty m_difficulty;

    // --- Trạng thái Game ---
    bool m_aiShouldMove;
    float m_aiThinkTimer;
    bool m_gameHasEnded;
    sf::Clock m_moveTimer;

    // --- UI Components (Sprite & Text) ---
    sf::Sprite m_background;
    sf::Sprite m_boardSprite;
    sf::Sprite m_turnactionBackground;
    sf::Texture* m_blackStoneTex;
    sf::Texture* m_whiteStoneTex;
    sf::Font& m_font;
    sf::Text m_messageText;
    sf::Text m_turnText;
    sf::Text m_gameOverText;

    // --- UI Components (Buttons) ---
    UI::Button m_pauseButton;
    UI::Button m_passButton;
    UI::Button m_undoBtn;
    UI::Button m_redoBtn;

    // --- UI Components (Complex) ---
    std::unique_ptr<UI::HistoryList> m_historyList;
    std::unique_ptr<UI::Timeline> m_timeline;
    std::unique_ptr<UI::BoardBreathEffect> m_breathEffect;

    // --- Undo/Redo Data ---
    std::stack<UIActionSnapshot> m_uiRedoStack;

    // --- Âm thanh ---
    std::vector<sf::Sound> m_randomPlaceSounds;

    sf::Sound m_soundPlace;
    sf::Sound m_soundCapture;
    sf::Sound m_soundPass;
    sf::Sound m_soundError;

    // --- Biến tính toán vị trí ---
    float m_boardTopLeftX;
    float m_boardTopLeftY;
    float m_cellSpacing;

    float m_timeLimitBlack; // Thời gian còn lại của Đen (giây)
    float m_timeLimitWhite; // Thời gian còn lại của Trắng (giây)
    bool m_isTimeLimitEnabled; // Có bật giới hạn không?

    // UI hiển thị giờ (nếu muốn)

    // 1. Nền bảng giờ
    sf::Sprite m_timerPanel;

    // 2. Icon đại diện (Quân cờ nhỏ)
    sf::Sprite m_timerIconBlack;
    sf::Sprite m_timerIconWhite;
    sf::Text m_timerTextBlack;
    sf::Text m_timerTextWhite;

    // Hàm helper định dạng giây thành "10:00"
    std::string formatTime(float seconds);

    // [THÊM MỚI] UI Kết quả trận đấu (Win Banner)
    sf::RectangleShape m_winPanel;
    sf::Text m_winText;

    std::unique_ptr<ScoringOverlay> m_scoringOverlay;
    bool m_isScoringMode; // Cờ đánh dấu đang tính điểm
};
