// src/GamePlay.cpp
#include "GamePlay.h"
#include "ResourceManager.h"
#include "GlobalSetting.h"
#include "ScaleEffect.h"
#include <iostream>
#include <cmath>
#include <string>
#include <sstream>
#include <filesystem> // Cần để tạo thư mục saves

// --- HÀM KHỞI TẠO ---
GamePlay::GamePlay(sf::RenderWindow& window, int boardSize, GameMode mode, AiDifficulty difficulty) :
    m_window(window),
    m_requestedState(GameStateType::NoChange),
    m_logic(boardSize),
    m_boardSize(boardSize),
    m_mode(mode),
    m_difficulty(difficulty),
    m_aiShouldMove(false),
    m_aiThinkTimer(0.f),
    m_gameHasEnded(false),
    // Load Textures
    m_background(ResourceManager::getInstance().getTexture("gameplay_background")),
    m_turnactionBackground(ResourceManager::getInstance().getTexture("gameplay_turnaction_background")),
    m_timerPanel(ResourceManager::getInstance().getTexture("gameplay_timer_bg")),



//    m_boardSprite(ResourceManager::getInstance().getTexture("gameplay_board_" + std::to_string(boardSize) + "x" + std::to_string(boardSize))),
//    m_blackStoneTex(ResourceManager::getInstance().getTexture("gameplay_stone_black_" + std::to_string(boardSize) + "x" + std::to_string(boardSize))),
//    m_whiteStoneTex(ResourceManager::getInstance().getTexture("gameplay_stone_white_" + std::to_string(boardSize) + "x" + std::to_string(boardSize))),

    m_boardSprite(ResourceManager::getInstance().getTexture( GlobalSetting::getInstance().getBoardTextureKey(boardSize) )),
    m_blackStoneTex(&ResourceManager::getInstance().getTexture( GlobalSetting::getInstance().getStoneTextureKey(true, boardSize) )),
    m_whiteStoneTex(&ResourceManager::getInstance().getTexture( GlobalSetting::getInstance().getStoneTextureKey(false, boardSize) )),

//    std::cout << boardSize << "\n";



    m_font(ResourceManager::getInstance().getFont("main_font")),
    // Buttons
    m_pauseButton(ResourceManager::getInstance().getTexture("gameplay_pause_btn"), {1542.f, 54.f}, true),
    m_passButton(ResourceManager::getInstance().getTexture("gameplay_pass_btn"), {1256.f, 209.f}, true),
    m_undoBtn(ResourceManager::getInstance().getTexture("gameplay_undo_btn"), {1375.f, 209.f}, true),
    m_redoBtn(ResourceManager::getInstance().getTexture("gameplay_redo_btn"), {1494.f, 209.f}, true)
{
    // --- 1. CẤU HÌNH VỊ TRÍ BÀN CỜ ---
    float boardDisplaySize = 740.f;
    float boardDisplayX = 430.f;
    float boardDisplayY = 123.f;
    float paddingTop = 80.f;
    float paddingBot = 25.f; // Lề của ảnh bàn cờ

    m_boardSprite.setPosition(boardDisplayX, boardDisplayY);
    m_boardTopLeftX = boardDisplayX + paddingTop;
    m_boardTopLeftY = boardDisplayY + paddingTop;
    float boardClickableSize = boardDisplaySize - (paddingTop + paddingBot);
    m_cellSpacing = boardClickableSize / (m_boardSize - 1);

    // --- 2. CẤU HÌNH TEXT ---
    m_messageText.setFont(m_font);
    m_messageText.setCharacterSize(20);
    m_messageText.setFillColor(sf::Color::Red);
    m_messageText.setPosition(boardDisplayX, boardDisplayY + boardDisplaySize + 10.f);

    m_turnText.setFont(m_font);
    m_turnText.setCharacterSize(24);
    m_turnText.setFillColor(sf::Color::White);
    m_turnText.setPosition(boardDisplayX, 20.f);

    m_gameOverText.setFont(m_font);
    m_gameOverText.setCharacterSize(40);
    m_gameOverText.setFillColor(sf::Color::Yellow);
    m_gameOverText.setString("GAME OVER");
    sf::FloatRect textBounds = m_gameOverText.getLocalBounds();
    m_gameOverText.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    m_gameOverText.setPosition(std::round(m_window.getSize().x / 2.f), std::round(m_window.getSize().y / 2.f));



    // --- CẤU HÌNH WIN BANNER (Thông báo thắng thua) ---
    // Panel nền: Màu đen mờ, viền trắng (giống phong cách bảng điểm)
    m_winPanel.setSize(sf::Vector2f(500.f, 80.f));
    m_winPanel.setFillColor(sf::Color(0, 0, 0, 200)); // Đen, Alpha 200
    m_winPanel.setOutlineColor(sf::Color(200, 200, 200));
    m_winPanel.setOutlineThickness(2.f);

    // Đặt tâm ở giữa để dễ căn chỉnh
    m_winPanel.setOrigin(250.f, 40.f);
    // Vị trí: Giữa màn hình theo chiều ngang, phía dưới một chút theo chiều dọc
    // (Ví dụ: Y = 800, gần nút Play)
    m_winPanel.setPosition(m_window.getSize().x / 2.f, 450.f);

    // Text nội dung
    m_winText.setFont(m_font);
    m_winText.setCharacterSize(32);
    m_winText.setStyle(sf::Text::Bold);




    // --- 3. CẤU HÌNH UI COMPONENTS ---
    // History List
    m_historyList = std::make_unique<UI::HistoryList>(
        sf::Vector2f(214.f, 440.f),
        sf::Vector2f(280.f, 563.f),
        ResourceManager::getInstance().getTexture("gameplay_historylist_background"),
        ResourceManager::getInstance().getTexture("gameplay_historylist_track"),
        ResourceManager::getInstance().getTexture("gameplay_historylist_icon_black"),
        ResourceManager::getInstance().getTexture("gameplay_historylist_icon_white"),
        ResourceManager::getInstance().getFont("main_font")
    );

    // Timeline
    m_timeline = std::make_unique<UI::Timeline>(
        sf::Vector2f(800.f, 65.f),
        sf::Vector2f(1200.f, 15.f),
        ResourceManager::getInstance().getTexture("gameplay_timeline_background"),
        ResourceManager::getInstance().getTexture("gameplay_timeline_tooltip_bg"),
        ResourceManager::getInstance().getFont("main_font")
    );


    sf::FloatRect bounds = m_turnactionBackground.getLocalBounds();
    m_turnactionBackground.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    m_turnactionBackground.setPosition(sf::Vector2f(1375.f, 209.f));  /// *******************************8

    // Breath Effect
//    m_breathEffect = std::make_unique<UI::BoardBreathEffect>(1.5f, 0.02f, 0.4f);

    // --- 4. CẤU HÌNH AUDIO ---
    m_soundPlace.setBuffer(ResourceManager::getInstance().getSoundBuffer("place_stone_01"));
    m_soundCapture.setBuffer(ResourceManager::getInstance().getSoundBuffer("capture_stone"));
    m_soundPass.setBuffer(ResourceManager::getInstance().getSoundBuffer("pass_move"));
    m_soundError.setBuffer(ResourceManager::getInstance().getSoundBuffer("error_move"));

    sf::Sound s1, s2, s3;
    s1.setBuffer(ResourceManager::getInstance().getSoundBuffer("place_stone_01"));
//    s2.setBuffer(ResourceManager::getInstance().getSoundBuffer("place_stone_2"));
//    s3.setBuffer(ResourceManager::getInstance().getSoundBuffer("place_stone_3"));

    m_randomPlaceSounds.push_back(s1);
//    m_randomPlaceSounds.push_back(s2);
//    m_randomPlaceSounds.push_back(s3);


    // [SỬA] Áp dụng Volume cho âm thanh
    float vol = GlobalSetting::getInstance().sfxVolume;
    m_soundPlace.setVolume(vol);
    m_soundCapture.setVolume(vol);
    m_soundPass.setVolume(vol);
    m_soundError.setVolume(vol);

    for(auto& s : m_randomPlaceSounds) s.setVolume(vol);


    // [LẤY TIME LIMIT TỪ SETTING]
    int limitSeconds = GlobalSetting::getInstance().getTimeLimitInSeconds();

    if (limitSeconds == -1) {
        m_isTimeLimitEnabled = false; // No Limit
        m_timeLimitBlack = 0;
        m_timeLimitWhite = 0;
    } else {
        m_isTimeLimitEnabled = true;
        m_timeLimitBlack = (float)limitSeconds;
        m_timeLimitWhite = (float)limitSeconds;
    }


    // [CẤU HÌNH BẢNG GIỜ]
    // 1. Setup Nền
    bounds = m_timerPanel.getLocalBounds();
    m_timerPanel.setOrigin(sf::Vector2f(bounds.width / 2.f, bounds.height / 2.f));
    m_timerPanel.setTexture(ResourceManager::getInstance().getTexture("gameplay_timer_bg"));
    // Đặt bảng ở góc trên bên phải
    m_timerPanel.setPosition(1373.f, 427.f);


    std::string blackKey = GlobalSetting::getInstance().getStoneTextureKey(true, 19);
    std::string whiteKey = GlobalSetting::getInstance().getStoneTextureKey(false, 19);

    m_timerIconBlack.setTexture(ResourceManager::getInstance().getTexture(blackKey));
    m_timerIconWhite.setTexture(ResourceManager::getInstance().getTexture(whiteKey));

    bounds = m_timerIconBlack.getLocalBounds();
    m_timerIconBlack.setOrigin(sf::Vector2f(bounds.width / 2.f, bounds.height / 2.f));
    bounds = m_timerIconWhite.getLocalBounds();
    m_timerIconWhite.setOrigin(sf::Vector2f(bounds.width / 2.f, bounds.height / 2.f));

    m_timerIconBlack.setPosition(1368.f, 408.f);
    m_timerIconWhite.setPosition(1368.f, 447.f);

// 3. Setup Text (Chữ giờ)
    m_timerTextBlack.setFont(m_font);
    m_timerTextBlack.setCharacterSize(20);
    m_timerTextBlack.setFillColor(sf::Color::White); // Hoặc màu nào nổi trên nền timer_bg
    // Đặt chữ bên phải Icon (Cách icon 35px)
    m_timerTextBlack.setPosition(1396.f, 395.f);

    m_timerTextWhite.setFont(m_font);
    m_timerTextWhite.setCharacterSize(20);
    m_timerTextWhite.setFillColor(sf::Color::White);
    m_timerTextWhite.setPosition(1396.f, 435.f);


    // --- 5. GÁN CALLBACKS ---
    m_pauseButton.setOnClick([this]() { this->onPauseClick(); });
    m_passButton.setOnClick([this]() { this->onPassClick(); });
    m_undoBtn.setOnClick([this]() { this->onUndoClick(); });
    m_redoBtn.setOnClick([this]() { this->onRedoClick(); });

    m_moveTimer.restart();


    m_isScoringMode = false;
    m_scoringOverlay = std::make_unique<ScoringOverlay>(
        m_boardSize, m_cellSpacing,
        sf::Vector2f(m_boardTopLeftX, m_boardTopLeftY),
        m_font // [MỚI] Truyền font vào
    );
}

// --- XỬ LÝ SỰ KIỆN ---
void GamePlay::handleEvent(sf::Event& event)
{
// 1. ƯU TIÊN CAO NHẤT: Xử lý đóng cửa sổ (Để lúc nào bấm X cũng tắt được game)
    if (event.type == sf::Event::Closed) {
        m_window.close();
        return;
    }

//    if(std::min(m_timeLimitBlack, m_timeLimitWhite) <= 0.f)
//    {
//        if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
//        {
//            sf::Vector2f mousePos = m_window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
//            if()
//        }
//        return;
//    }

// [MỚI] Logic thoát khi đang hiện bảng điểm
 // 2. [QUAN TRỌNG] Ưu tiên nhì: Kiểm tra Bảng điểm ĐANG HIỆN
    // Phải đặt cái này TRƯỚC logic m_gameHasEnded
    if (m_isScoringMode && m_scoringOverlay && m_scoringOverlay->isScoreboardVisible())
    {
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mousePos = m_window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});

            // [SỬA] Truyền thêm m_window.getSize() vào hàm contains
            if (m_scoringOverlay->contains(mousePos))
            {
                m_requestedState = GameStateType::MainMenu;
            }
        }
        return; // Chặn tất cả các xử lý khác
    }

// 3. Logic Game Over (Khi hiệu ứng đang chạy nhưng bảng điểm chưa hiện)
    // Nó chặn người dùng nghịch ngợm khi đang tính điểm
    if (m_gameHasEnded) {
        return;
    }

    m_pauseButton.handleEvent(event, m_window);
    m_passButton.handleEvent(event, m_window);
    m_undoBtn.handleEvent(event, m_window);
    m_redoBtn.handleEvent(event, m_window);
    m_historyList->handleEvent(event, m_window);
    m_timeline->handleEvent(event, m_window);

    if (event.type == sf::Event::MouseButtonPressed)
    {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mousePos = m_window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
            // Kiểm tra nếu click vào nút thì không xử lý bàn cờ
            if (m_pauseButton.getSprite().getGlobalBounds().contains(mousePos) ||
                m_passButton.getSprite().getGlobalBounds().contains(mousePos) ||
                m_undoBtn.getSprite().getGlobalBounds().contains(mousePos) ||
                m_redoBtn.getSprite().getGlobalBounds().contains(mousePos))
            {
                // Clicked UI -> Do nothing
            }
            else
            {
                onBoardClick(event.mouseButton.x, event.mouseButton.y);
            }
        }
    }
}

// --- CẬP NHẬT LOGIC ---
// src/GamePlay.cpp

GameStateType GamePlay::update(float deltaTime)
{
    // 1. Cập nhật Scoring Overlay
    if (m_isScoringMode && m_scoringOverlay) {
        m_scoringOverlay->update(deltaTime);

        if (m_scoringOverlay->isAnimationFinished()) {
            // Chốt điểm khi animation xong
            if (m_gameOverText.getString() == "CALCULATING TERRITORY...") {
                finalizeScore();
            }
        }
    }

    // 2. [SỬA] LOGIC TIME LIMIT (Đếm ngược)
    if (!m_gameHasEnded && m_isTimeLimitEnabled && !m_isScoringMode)
    {
        // Lượt Đen
        if (m_logic.isBlacksTurn())
        {
            m_timeLimitBlack -= deltaTime;
            if (m_timeLimitBlack <= 0.f)
            {
                m_timeLimitBlack = 0.f;
                m_gameHasEnded = true;

                // Setup Win Banner cho Trắng thắng
                m_winText.setString("TIME OUT! WHITE WINS!");
                m_winText.setFillColor(sf::Color::Red);

                // Căn giữa vào Panel
                sf::FloatRect b = m_winText.getLocalBounds();
                m_winText.setOrigin(b.left + b.width/2.f, b.top + b.height/2.f);
                m_winText.setPosition(m_winPanel.getPosition());

                m_turnText.setString("");
            }
        }
        // Lượt Trắng
        else
        {
            m_timeLimitWhite -= deltaTime;
            if (m_timeLimitWhite <= 0.f)
            {
                m_timeLimitWhite = 0.f;
                m_gameHasEnded = true;

                m_winText.setString("TIME OUT! BLACK WINS!");
                m_winText.setFillColor(sf::Color::Red);

                sf::FloatRect b = m_winText.getLocalBounds();
                m_winText.setOrigin(b.left + b.width/2.f, b.top + b.height/2.f);
                m_winText.setPosition(m_winPanel.getPosition());

                m_turnText.setString("");
            }
        }

        // Cập nhật Text đồng hồ
        m_timerTextBlack.setString(formatTime(m_timeLimitBlack));
        m_timerTextWhite.setString(formatTime(m_timeLimitWhite));
    }

    // 3. Update UI (Nút bấm)
    if (!m_isScoringMode || (m_scoringOverlay && !m_scoringOverlay->isScoreboardVisible())) {
        m_pauseButton.update(m_window);
        m_passButton.update(m_window);
        m_undoBtn.update(m_window);
        m_redoBtn.update(m_window);
        if(m_historyList) m_historyList->update(m_window);
    }
    if(m_timeline) m_timeline->update(deltaTime, m_window);

    // 4. Logic Turn Text
    if (!m_gameHasEnded) {
        m_turnText.setString(m_logic.isBlacksTurn() ? "Turn: Black" : "Turn: White");
    }

    // 5. Logic Con trỏ chuột
    if (!m_isScoringMode) {
        bool isHovering = false;
        if (m_pauseButton.isHoveredAndInteractive() || m_passButton.isHoveredAndInteractive() ||
            m_undoBtn.isHoveredAndInteractive() || m_redoBtn.isHoveredAndInteractive()) isHovering = true;

        sf::Cursor cursor;
        if (isHovering) { if (cursor.loadFromSystem(sf::Cursor::Hand)) m_window.setMouseCursor(cursor); }
        else { if (cursor.loadFromSystem(sf::Cursor::Arrow)) m_window.setMouseCursor(cursor); }
    }

    // 6. Logic AI
    if (!m_gameHasEnded && m_mode == GameMode::PlayerVsAI && m_aiShouldMove) {
        m_aiThinkTimer += deltaTime;
        if (m_aiThinkTimer > 0.5f) {
            m_aiThinkTimer = 0.f;
            m_aiShouldMove = false;
            handleAiTurn();
        }
    }

    // 7. [QUAN TRỌNG] Trả về State và Reset
    GameStateType stateToReturn = m_requestedState;
    m_requestedState = GameStateType::NoChange;
    return stateToReturn;
}

// --- VẼ ---
void GamePlay::draw()
{
    m_window.clear(sf::Color::Black);
    m_window.draw(m_background);
    m_window.draw(m_boardSprite);
    m_window.draw(m_turnactionBackground);
    drawStones();

    // Vẽ Cụm Đồng hồ (nếu bật)
    if (m_isTimeLimitEnabled)
    {
        // 1. Vẽ nền bảng
        m_window.draw(m_timerPanel);

        // 2. Vẽ icon quân cờ
        m_window.draw(m_timerIconBlack);
        m_window.draw(m_timerIconWhite);

        // 3. Vẽ chữ thời gian
        m_window.draw(m_timerTextBlack);
        m_window.draw(m_timerTextWhite);
    }

    // [SỬA] Logic vẽ kết quả
    if (m_isScoringMode)
    {
        // Trường hợp 1: Tính điểm -> Vẽ Bảng To
        m_scoringOverlay->draw(m_window);
    }
    else if (m_gameHasEnded)
    {
        // Trường hợp 2: Hết giờ (GameEnded nhưng ko phải ScoringMode) -> Vẽ Banner Nhỏ
        m_window.draw(m_winPanel);
        m_window.draw(m_winText);
    }
    else
    {
        // Trường hợp 3: Đang chơi -> Vẽ chữ Turn
        m_window.draw(m_turnText);
    }

//    // Vẽ Đồng hồ (nếu bật)
//    if (m_isTimeLimitEnabled) {
//        m_window.draw(m_timerTextBlack);
//        m_window.draw(m_timerTextWhite);
//    }

    // UI khác
    m_pauseButton.draw(m_window);
    m_passButton.draw(m_window);
    m_undoBtn.draw(m_window);
    m_redoBtn.draw(m_window);
    m_historyList->draw(m_window);
    m_timeline->draw(m_window);
    m_window.draw(m_messageText);

    // (Đã bỏ việc vẽ m_gameOverText ở cuối vì đã có logic trên xử lý)
}

// --- LOGIC VẼ QUÂN CỜ (Có hiệu ứng hô hấp) ---
void GamePlay::drawStones()
{
    sf::Sprite stoneSprite;
//    float baseStoneScale = (m_cellSpacing / m_blackStoneTex.getSize().x) * 0.95f;

    for (int y = 0; y < m_boardSize; ++y)
    {
        for (int x = 0; x < m_boardSize; ++x)
        {
            StoneType stone = m_logic.getStoneAt(x, y);
            if (stone == StoneType::Empty) continue;

//            if(stone == StoneType::Black)
//            {
//                stoneSprite.setTexture(m_blackStoneTex);
//            }
//            else stoneSprite.setTexture(m_whiteStoneTex);
//
//            m_window.draw(stoneSprite);

//            float finalScale = m_breathEffect->getScaleForStone(x, y, baseStoneScale);
            stoneSprite.setTexture((stone == StoneType::Black) ? *m_blackStoneTex : *m_whiteStoneTex);
            sf::FloatRect texBounds = stoneSprite.getLocalBounds();
            stoneSprite.setOrigin(texBounds.width / 2.f, texBounds.height / 2.f);
//            stoneSprite.setScale(finalScale, finalScale);
            stoneSprite.setPosition(std::round(m_boardTopLeftX + (x * m_cellSpacing)), std::round(m_boardTopLeftY + (y * m_cellSpacing)));
            m_window.draw(stoneSprite);
        }
    }
}

// --- LOGIC CLICK BÀN CỜ ---
void GamePlay::onBoardClick(int mouseX, int mouseY)
{
    if (m_gameHasEnded) return;
    if (m_mode == GameMode::PlayerVsAI && !m_logic.isBlacksTurn()) {
         m_messageText.setString("Not your turn!");
         return;
    }

    sf::Vector2i boardCoords = getBoardCoordsFromMouse(mouseX, mouseY);
    int x = boardCoords.x;
    int y = boardCoords.y;
    if (x == -1 || y == -1) return;

    bool isBlackMove = m_logic.isBlacksTurn();
    float thinkingTime = m_moveTimer.restart().asSeconds();

    MoveResult result = m_logic.attemptMove(x, y);
    float currentVol = GlobalSetting::getInstance().sfxVolume;

    if (result.success)
    {
        // Xóa lịch sử Redo khi có nước đi mới
        while (!m_uiRedoStack.empty()) m_uiRedoStack.pop();

        m_messageText.setString("");
        std::string notation = convertCoordsToNotation(x, y);

        m_historyList->addMove(isBlackMove, notation);
        m_timeline->addMove(thinkingTime, isBlackMove, notation);

        if (!result.capturedStones.empty())
        {
//            float capturePitch = 0.98f + (std::rand() % 5) / 100.f;
            float capturePitch = 0.90f + (std::rand() % 15) / 100.f;
            m_soundCapture.setPitch(capturePitch);
            m_soundCapture.setVolume(currentVol);
            m_soundCapture.play();
        }
        else
        {
            // [THAY THẾ] Random âm thanh đặt quân

            if (!m_randomPlaceSounds.empty())
            {
                int randomIndex = rand() % m_randomPlaceSounds.size();
                // Cần stop trước khi play để tránh lỗi nếu âm thanh đó đang chạy (tùy chọn)
//                m_randomPlaceSounds[randomIndex].setPitch(0.95f + (rand() % 10) / 100.f); // Thêm chút biến thiên pitch cho tự nhiên
                m_randomPlaceSounds[randomIndex].setPitch(0.90f + (rand() % 20) / 100.f); // Thêm chút biến thiên pitch cho tự nhiên
                m_randomPlaceSounds[randomIndex].setVolume(currentVol);
                m_randomPlaceSounds[randomIndex].play();
            }
            else
            {
//                float placePitch = 0.95f + (std::rand() % 11) / 100.f;
                float placePitch = 0.90f + (std::rand() % 20) / 100.f;
                m_soundPlace.setPitch(placePitch);
                m_soundPlace.setVolume(currentVol);
                m_soundPlace.play(); // Fallback nếu vector rỗng
            }
        }

        if (m_mode == GameMode::PlayerVsAI) m_aiShouldMove = true;
    }
    else
    {
        m_messageText.setString(result.message);
        m_soundError.setVolume(currentVol);
        m_soundError.play();
    }
}

// --- LOGIC PASS ---
void GamePlay::onPassClick()
{
    if (m_gameHasEnded) return;
    if (m_mode == GameMode::PlayerVsAI && !m_logic.isBlacksTurn()) {
         m_messageText.setString("Not your turn!");
         return;
    }

    while (!m_uiRedoStack.empty()) m_uiRedoStack.pop();

    bool isBlackMove = m_logic.isBlacksTurn();
    float thinkingTime = m_moveTimer.restart().asSeconds();
    MoveResult result = m_logic.attemptPass();

    m_historyList->addMove(isBlackMove, "Pass");
    m_timeline->addMove(thinkingTime, isBlackMove, "Pass");
    m_messageText.setString(result.message);
    m_soundPass.play();

    if (result.gameEnded)
    {
        m_gameHasEnded = true;
        m_gameOverText.setString("CALCULATING TERRITORY...");

        // Căn giữa lại text vì nội dung thay đổi
        sf::FloatRect textBounds = m_gameOverText.getLocalBounds();
        m_gameOverText.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
        m_gameOverText.setPosition(m_window.getSize().x / 2.f, m_window.getSize().y / 2.f);

        // --- KÍCH HOẠT SCORING OVERLAY ---
        m_isScoringMode = true; // Bật cờ vẽ overlay

        // 1. Tính toán lãnh thổ từ Logic
        auto territoryMap = m_logic.calculateTerritory();

        // 2. Lấy bàn cờ hiện tại
        auto currentBoard = m_logic.getBoard();

        // 3. Bắt đầu chạy hiệu ứng
        if (m_scoringOverlay)
        {
            m_scoringOverlay->startAnimation(territoryMap, currentBoard);
        }

        // Ẩn chữ Turn đi cho đỡ rối
        m_turnText.setString("");
    }
    else if (m_mode == GameMode::PlayerVsAI)
    {
        m_aiShouldMove = true;
    }
}

// --- LOGIC UNDO ---
void GamePlay::onUndoClick()
{
    if (m_mode == GameMode::PlayerVsAI && m_aiShouldMove) return;

    auto performSingleUndo = [&]() {
        if (!m_logic.canUndo()) return false;

        // Lưu dữ liệu UI vào stack để Redo
        UIActionSnapshot snapshot;
        snapshot.isBlack = !m_logic.isBlacksTurn();
        snapshot.notation = m_historyList->getLastMoveNotation();
        snapshot.thinkingTime = m_timeline->getLastMoveTime();
        m_uiRedoStack.push(snapshot);

        m_logic.undo();
        m_historyList->removeLastMove();
        m_timeline->removeLastSegment();

        return true;
    };

    if (m_mode == GameMode::PlayerVsAI) {
        if (performSingleUndo()) performSingleUndo();
    } else {
        performSingleUndo();
    }

    if (m_gameHasEnded) m_gameHasEnded = false;
    m_messageText.setString("Undo.");
}

// --- LOGIC REDO ---
void GamePlay::onRedoClick()
{
    if (m_mode == GameMode::PlayerVsAI && m_aiShouldMove) return;

    auto performSingleRedo = [&]() {
        if (!m_logic.canRedo()) return false;
        if (m_uiRedoStack.empty()) return false;

        m_logic.redo();

        UIActionSnapshot snapshot = m_uiRedoStack.top();
        m_uiRedoStack.pop();

        m_historyList->addMove(snapshot.isBlack, snapshot.notation);
        // animate = false để hiện tức thì
        m_timeline->addMove(snapshot.thinkingTime, snapshot.isBlack, snapshot.notation, false);

        return true;
    };

    if (m_mode == GameMode::PlayerVsAI) {
        if (performSingleRedo()) performSingleRedo();
    } else {
        performSingleRedo();
    }
    m_messageText.setString("Redo.");
}

// --- LOGIC LƯU GAME ---
void GamePlay::performSaveGame(int slotIndex)
{
    std::string fileName = "slot_" + std::to_string(slotIndex);
    std::string txtPath = "assets/saves/" + fileName + ".txt";
    std::string pngPath = "assets/saves/" + fileName + ".png";

    // Tạo thư mục nếu chưa có
    namespace fs = std::filesystem;
    if (!fs::exists("assets/saves")) fs::create_directories("assets/saves");

    SaveInfo info;
    info.slotIndex = slotIndex;
    info.userTitle = "Game " + std::to_string(slotIndex);
    info.timestamp = getCurrentTimestamp();
    info.boardSize = m_boardSize;
    info.modeStr = (m_mode == GameMode::PlayerVsPlayer) ? "PvP" : "PvAI";
    info.status = m_gameHasEnded ? "Finished" : "Ongoing";

    if (m_logic.saveToFile(txtPath, info, m_timeLimitBlack, m_timeLimitWhite))
    {
        saveThumbnail(pngPath);
        m_messageText.setString("Saved Slot " + std::to_string(slotIndex));
        std::cout << "Saved: " << txtPath << std::endl;
    }
    else
    {
        m_messageText.setString("Save Failed!");
    }
}

// --- LOGIC CHỤP ẢNH THUMBNAIL ---
void GamePlay::saveThumbnail(const std::string& filename)
{
    sf::RenderTexture rt;
    // Kích thước ảnh 400x400
    if (!rt.create(400, 400)) return;

    rt.clear(sf::Color::Transparent);

    // 1. Vẽ Nền
    sf::Vector2u texSize = m_boardSprite.getTexture()->getSize();
    float originalSize = (float)texSize.x; // 700.f
    float scaleFactor = 400.f / originalSize;

    sf::Sprite bgCopy = m_boardSprite;
    bgCopy.setPosition(0.f, 0.f);
    bgCopy.setScale(scaleFactor, scaleFactor);
    rt.draw(bgCopy);

    // 2. Vẽ Quân Cờ
    sf::Sprite stoneCopy;
    // Điều chỉnh padding cho khớp với ảnh gốc của bạn
    float originalPaddingTop = 80.f;
    float originalPaddingBot = 25.f;
    float scaledPaddingTop = originalPaddingTop * scaleFactor;
    float scaledPaddingBot = originalPaddingBot * scaleFactor;
    float scaledBoardWidth = 400.f - (scaledPaddingTop + scaledPaddingBot);
    float scaledCellSpace = scaledBoardWidth / (m_boardSize - 1);
    float stoneScale = (scaledCellSpace / m_blackStoneTex->getSize().x) * 0.95f;

    for (int y = 0; y < m_boardSize; ++y) {
        for (int x = 0; x < m_boardSize; ++x) {
            StoneType s = m_logic.getStoneAt(x, y);
            if (s == StoneType::Empty) continue;

            stoneCopy.setTexture((s == StoneType::Black) ? *m_blackStoneTex : *m_whiteStoneTex);
            sf::FloatRect bounds = stoneCopy.getLocalBounds();
            stoneCopy.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            stoneCopy.setScale(stoneScale, stoneScale);
            stoneCopy.setPosition(
                std::round(scaledPaddingTop + x * scaledCellSpace),
                std::round(scaledPaddingTop + y * scaledCellSpace)
            );
            rt.draw(stoneCopy);
        }
    }

    rt.display();
    rt.getTexture().copyToImage().saveToFile(filename);
}

std::string GamePlay::getCurrentTimestamp()
{
    std::time_t now = std::time(nullptr);
    char buf[80];
    std::strftime(buf, sizeof(buf), "%d %b %Y, %H:%M", std::localtime(&now));
    return std::string(buf);
}

void GamePlay::performLoadGame(const std::string& filePath)
{
    float loadedTimeB = 0.f;
    float loadedTimeW = 0.f;

    if (m_logic.loadFromFile(filePath, loadedTimeB, loadedTimeW))
    {
        m_historyList->clear();
        m_timeline->clear();
        // Cập nhật lại kích thước nếu cần
        m_boardSize = m_logic.getBoardSize();

        std::string suffix = "_" + std::to_string(m_boardSize) + "x" + std::to_string(m_boardSize);
        m_boardSprite.setTexture(ResourceManager::getInstance().getTexture("gameplay_board" + suffix));
        m_blackStoneTex = &ResourceManager::getInstance().getTexture("gameplay_stone_black" + suffix);
        m_whiteStoneTex = &ResourceManager::getInstance().getTexture("gameplay_stone_white" + suffix);

        // Tính toán lại khoảng cách ô (m_cellSpacing)
        float boardDisplaySize = 740.f;
        float paddingTop = 80.f;
        float paddingBot = 25.f;
        float boardClickableSize = boardDisplaySize - (paddingTop + paddingBot);

        m_cellSpacing = boardClickableSize / (m_boardSize - 1);

        m_scoringOverlay = std::make_unique<ScoringOverlay>(
            m_boardSize,
            m_cellSpacing,
            sf::Vector2f(m_boardTopLeftX, m_boardTopLeftY),
            m_font
        );

        m_historyList->clear();
        m_timeline->clear();

        m_gameHasEnded = false;
        m_isScoringMode = false;
        m_turnText.setString(m_logic.isBlacksTurn() ? "Turn: Black" : "Turn: White");
        m_gameOverText.setString("");

        // 2. [MỚI] Cập nhật thời gian load được
        m_timeLimitBlack = loadedTimeB;
        m_timeLimitWhite = loadedTimeW;

        // Kiểm tra xem có bật time limit không (nếu save game có thời gian > 0)
        if (m_timeLimitBlack > 0 || m_timeLimitWhite > 0)
        {
            m_isTimeLimitEnabled = true;

            std::string blackKey = GlobalSetting::getInstance().getStoneTextureKey(true, 19);
            std::string whiteKey = GlobalSetting::getInstance().getStoneTextureKey(false, 19);

            m_timerIconBlack.setTexture(ResourceManager::getInstance().getTexture(blackKey));
            m_timerIconWhite.setTexture(ResourceManager::getInstance().getTexture(whiteKey));
        }
        else
        {
            // Nếu save game là "No Limit" (thời gian = 0 hoặc -1)
            m_isTimeLimitEnabled = false;
        }

        // Cập nhật Text ngay
        m_timerTextBlack.setString(formatTime(m_timeLimitBlack));
        m_timerTextWhite.setString(formatTime(m_timeLimitWhite));

        // (Nếu size thay đổi, lý tưởng nhất là Game.cpp nên tạo mới GamePlay với size đúng trước khi load)
        std::cout << "Game Loaded!" << std::endl;
    }
}

// --- LOGIC AI (Đơn giản) ---
void GamePlay::handleAiTurn()
{
    if (m_gameHasEnded) return;
    while (!m_uiRedoStack.empty()) m_uiRedoStack.pop();

    bool moveMade = false;
    for (int y = 0; y < m_boardSize; ++y) {
        for (int x = 0; x < m_boardSize; ++x) {
            bool isBlackMove = m_logic.isBlacksTurn();
            MoveResult result = m_logic.attemptMove(x, y);
            if (result.success) {
                float aiThinkingTime = m_moveTimer.restart().asSeconds();
                std::string notation = convertCoordsToNotation(x, y);
                m_historyList->addMove(isBlackMove, notation);
                m_timeline->addMove(aiThinkingTime, isBlackMove, notation);
                m_messageText.setString("");
                if (!result.capturedStones.empty())
                {
                    float capturePitch = 0.98f + (std::rand() % 5) / 100.f;
                    m_soundCapture.setPitch(capturePitch);
                    m_soundCapture.play();
                }
                else
                {
                    float placePitch = 0.95f + (std::rand() % 11) / 100.f;

                    if (!m_randomPlaceSounds.empty())
                    {
                        int idx = std::rand() % m_randomPlaceSounds.size();
                        m_randomPlaceSounds[idx].setPitch(placePitch);
                        m_randomPlaceSounds[idx].play();
                    }
                    else
                    {
                        m_soundPlace.setPitch(placePitch);
                        m_soundPlace.play();
                    }
                }
                moveMade = true;
                break;
            }
        }
        if (moveMade) break;
    }
    if (!moveMade) {
        bool isBlackMove = m_logic.isBlacksTurn();
        MoveResult result = m_logic.attemptPass();
        float aiThinkingTime = m_moveTimer.restart().asSeconds();
        m_historyList->addMove(isBlackMove, "Pass");
        m_timeline->addMove(aiThinkingTime, isBlackMove, "Pass");
        m_messageText.setString(result.message);
        m_soundPass.play();
        if (result.gameEnded) {
            m_gameHasEnded = true;
            m_turnText.setString("");
        }
    }
}

// --- CÁC HÀM HELPER KHÁC ---
sf::Vector2i GamePlay::getBoardCoordsFromMouse(int mouseX, int mouseY)
{
    sf::Vector2f mousePos = m_window.mapPixelToCoords({mouseX, mouseY});
    float relativeX = mousePos.x - m_boardTopLeftX;
    float relativeY = mousePos.y - m_boardTopLeftY;
    int x = static_cast<int>(std::round(relativeX / m_cellSpacing));
    int y = static_cast<int>(std::round(relativeY / m_cellSpacing));
    if (x < 0 || x >= m_boardSize || y < 0 || y >= m_boardSize) return {-1, -1};
    float clickRadius = m_cellSpacing / 2.f;
    float distSq = std::pow(relativeX - (x * m_cellSpacing), 2) + std::pow(relativeY - (y * m_cellSpacing), 2);
    if (distSq > std::pow(clickRadius, 2)) return {-1, -1};
    return {x, y};
}

std::string GamePlay::convertCoordsToNotation(int x, int y)
{
    const std::string COLS = "ABCDEFGHJKLMNOPQRST";
    if (x < 0 || x >= COLS.length()) return "??";
    char colChar = COLS[x];
    std::string rowStr = std::to_string(y + 1);
    return colChar + rowStr;
}

void GamePlay::onPauseClick()
{
    m_requestedState = GameStateType::PauseMenu;
}

void GamePlay::finalizeScore()
{
    int blackScore = 0; // Số quân đen
    int whiteScore = 0; // Số quân trắng
    int blackTerritory = 0;
    int whiteTerritory = 0;
// [SỬA] Lấy Komi từ cài đặt thay vì số cứng 6.5
    float komi = GlobalSetting::getInstance().getKomiValue();

    const auto& board = m_logic.getBoard();
    auto territoryMap = m_logic.calculateTerritory();

    for (int y = 0; y < m_boardSize; ++y) {
        for (int x = 0; x < m_boardSize; ++x) {
            // Đếm quân cờ
            if (board[y][x] == StoneType::Black) blackScore++;
            else if (board[y][x] == StoneType::White) whiteScore++;

            // Đếm lãnh thổ
            if (territoryMap[y][x] == TerritoryOwner::Black) blackTerritory++;
            else if (territoryMap[y][x] == TerritoryOwner::White) whiteTerritory++;
        }
    }

    // Đóng gói dữ liệu
    ScoreData data;
    data.blackStones = blackScore;
    data.blackTerritory = blackTerritory;
    data.whiteStones = whiteScore;
    data.whiteTerritory = whiteTerritory;
    data.komi = komi;

    // Gửi sang Overlay để hiển thị
    if (m_scoringOverlay) {
        m_scoringOverlay->setScoreData(data);
    }

    // Xóa text GameOver cũ đi vì bảng điểm đã hiện rồi
    m_gameOverText.setString("");
}

// Helper function
std::string GamePlay::formatTime(float seconds) {
    int totalSec = (int)seconds;
    int m = totalSec / 60;
    int s = totalSec % 60;

    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << m << ":"
       << std::setfill('0') << std::setw(2) << s;
    return ss.str();
}
