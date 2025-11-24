// src/Game.cpp
#include "Game.h"
#include "MainMenu.h"
#include "NewGame.h"
#include "SizeSelection.h"
#include "GamePlay.h"
#include "Setting.h"
#include "About.h"
#include "Pause.h"
#include "SavedGame.h" // <-- QUAN TRỌNG: Phải include file này
#include <filesystem>  // Cần cho getNextAvailableSlotIndex

Game::Game(unsigned int width, unsigned int height, const std::string& title) :
    m_window(sf::VideoMode(width, height), title),
    m_currentState(nullptr),
    m_overlayState(nullptr),
    m_nextGameMode(GameMode::PlayerVsPlayer),
    m_nextDifficulty(AiDifficulty::Easy),
    m_nextBoardSize(19),
    // Khởi tạo biến mới
    m_nextLoadFile(""),
    m_currentSlotIndex(-1)
{
    m_window.setFramerateLimit(60);
    m_dimOverlay.setSize(sf::Vector2f((float)width, (float)height));
    m_dimOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    m_currentState = createState(GameStateType::MainMenu);

    // --- [THÊM ĐOẠN NÀY ĐỂ CĂN GIỮA] ---
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    int centerX = (int)(desktop.width - width) / 2;
    int centerY = (int)(desktop.height - height) / 2 - 50;

    // Đảm bảo cửa sổ không bị trôi lên trên thanh taskbar nếu màn hình nhỏ
    if (centerY < 0) centerY = 0;
    if (centerX < 0) centerX = 0;

    m_window.setPosition(sf::Vector2i(centerX, centerY));
}

// ... (run, handleEvents, update, draw GIỮ NGUYÊN) ...
// ------------------------------------------------------------
// CÁC HÀM CÒN THIẾU TRONG GAME LOOP
// ------------------------------------------------------------

void Game::run()
{
    while (m_window.isOpen())
    {
        // Tính toán thời gian giữa 2 frame (delta time)
        // Giúp game chạy mượt mà độc lập với tốc độ máy
        sf::Time deltaTime = m_clock.restart();

        handleEvents();
        update(deltaTime);
        draw();
    }
}

void Game::handleEvents()
{
    sf::Event event;
    while (m_window.pollEvent(event))
    {
        // Xử lý sự kiện đóng cửa sổ (nút X)
        if (event.type == sf::Event::Closed)
        {
            m_window.close();
            return;
        }

        // CƠ CHẾ ƯU TIÊN SỰ KIỆN (Event Routing)

        // 1. Nếu có màn hình phủ (Pause, Settings, About...), chỉ nó nhận sự kiện
        if (m_overlayState)
        {
            m_overlayState->handleEvent(event);
        }
        // 2. Nếu không, màn hình chính (Menu, GamePlay) mới nhận sự kiện
        else if (m_currentState)
        {
            m_currentState->handleEvent(event);
        }
    }
}

void Game::update(sf::Time deltaTime)
{
    float dtSeconds = deltaTime.asSeconds();

    // 1. Cập nhật Overlay (Ưu tiên cao nhất)
    if (m_overlayState)
    {
        // Overlay trả về yêu cầu (ví dụ: GoBack, Quit...)
        GameStateType request = m_overlayState->update(dtSeconds);
        handleOverlayRequest(request);

        // Khi có Overlay (ví dụ đang Pause), ta thường KHÔNG update logic game bên dưới
        return;
    }

    // 2. Cập nhật State chính
    if (m_currentState)
    {
        // State chính trả về yêu cầu (ví dụ: Chuyển từ Menu -> NewGame)
        GameStateType request = m_currentState->update(dtSeconds);
        handleMainRequest(request);
    }
}

void Game::draw()
{
    // Xóa màn hình cũ (màu đen)
    m_window.clear(sf::Color::Black);

    // 1. Vẽ State chính trước (lớp dưới cùng)
    if (m_currentState)
    {
        m_currentState->draw();
    }

    // 2. Vẽ Overlay đè lên trên (nếu có)
    if (m_overlayState)
    {
        // Vẽ lớp phủ mờ để làm tối màn hình chính
        m_window.draw(m_dimOverlay);

        // Vẽ nội dung overlay (bảng Pause, bảng Settings...)
        m_overlayState->draw();
    }

    // Hiển thị frame lên màn hình
    m_window.display();
}


int Game::getNextAvailableSlotIndex()
{
    int idx = 1;
    namespace fs = std::filesystem;
    // Tìm số slot chưa tồn tại (slot_1, slot_2...)
    while (fs::exists("assets/saves/slot_" + std::to_string(idx) + ".txt")) {
        idx++;
    }
    return idx;
}

void Game::handleMainRequest(GameStateType request)
{
    if (request == GameStateType::NoChange) return;
    if (request == GameStateType::Quit) { m_window.close(); return; }

    if (request == GameStateType::MainMenu || request == GameStateType::NewGame)
    {
        m_currentState = createState(request);
    }
    else if (request == GameStateType::SizeSelect)
    {
        NewGame* ng = dynamic_cast<NewGame*>(m_currentState.get());
        if (ng) {
            m_nextGameMode = ng->getSelectedGameMode();
        }
        m_currentState = createState(request);
    }
    else if (request == GameStateType::GamePlay) // Vào từ New Game
    {
        SizeSelection* ss = dynamic_cast<SizeSelection*>(m_currentState.get());
        if (ss) {
            m_nextBoardSize = ss->getSelectedSize();
            m_nextDifficulty = ss->getSelectedDifficulty();
        }

        // Game mới -> Chưa có slot -> Set = -1
        m_currentSlotIndex = -1;

        m_currentState = createState(request);
    }
    else if (request == GameStateType::SavedGame) // Vào từ Load Game hoặc Mở Menu Save
    {
        SavedGame* saveMenu = dynamic_cast<SavedGame*>(m_currentState.get());

        if (saveMenu) {
            // TRƯỜNG HỢP 1: Đang ở menu Save -> Bấm Load -> Vào Game
            m_nextLoadFile = saveMenu->getFileToLoad(); // Lỗi của bạn đã được sửa ở đây

            // Lấy Slot Index từ tên file (để sau này Save đè lên đúng chỗ)
            std::string filename = std::filesystem::path(m_nextLoadFile).stem().string(); // "slot_5"
            try {
                m_currentSlotIndex = std::stoi(filename.substr(5)); // Lấy số 5
            } catch (...) {
                m_currentSlotIndex = -1;
            }

            // Tạo GamePlay và Load
            auto gp = std::make_unique<GamePlay>(m_window, 19, GameMode::PlayerVsPlayer, AiDifficulty::Easy);
            gp->performLoadGame(m_nextLoadFile);
            m_currentState = std::move(gp);
        }
        else {
            // TRƯỜNG HỢP 2: Đang ở MainMenu -> Mở Menu Save
            m_currentState = createState(GameStateType::SavedGame);
        }
    }
    else if (request == GameStateType::PauseMenu || request == GameStateType::Settings || request == GameStateType::About)
    {
        m_overlayState = createState(request);
    }
}

void Game::handleOverlayRequest(GameStateType request)
{
    if (request == GameStateType::NoChange) return;

    if (request == GameStateType::GoBack) {
        m_overlayState.reset();
    }
    else if (request == GameStateType::Settings || request == GameStateType::About) {
        m_overlayState = createState(request);
    }
    else if (request == GameStateType::MainMenu) {
        m_overlayState.reset();
        m_currentState = createState(GameStateType::MainMenu);
    }
    else if (request == GameStateType::Quit) {
        m_window.close();
    }
    else if (request == GameStateType::ResetGame) {
        m_overlayState.reset();
        // Reset thì giữ nguyên Slot Index cũ
        m_currentState = createState(GameStateType::GamePlay);
    }
    else if (request == GameStateType::SaveGameRequest) {
        // Xử lý Save Game
        GamePlay* gp = dynamic_cast<GamePlay*>(m_currentState.get());
        if (gp) {
            // Nếu là game mới (-1), tìm slot trống mới
            if (m_currentSlotIndex == -1) {
                m_currentSlotIndex = getNextAvailableSlotIndex();
            }
            // Lưu vào slot hiện tại
            gp->performSaveGame(m_currentSlotIndex);
        }
    }
}

std::unique_ptr<GameState> Game::createState(GameStateType state)
{
    switch (state)
    {
        case GameStateType::MainMenu: return std::make_unique<MainMenu>(m_window);
        case GameStateType::NewGame: return std::make_unique<NewGame>(m_window);
        case GameStateType::SizeSelect: return std::make_unique<SizeSelection>(m_window, m_nextGameMode); // SizeSelect chỉ cần Mode
        case GameStateType::GamePlay: return std::make_unique<GamePlay>(m_window, m_nextBoardSize, m_nextGameMode, m_nextDifficulty);
        case GameStateType::SavedGame: return std::make_unique<SavedGame>(m_window); // Menu Load

        case GameStateType::Settings: return std::make_unique<Setting>(m_window);
        case GameStateType::About: return std::make_unique<About>(m_window);
        case GameStateType::PauseMenu: return std::make_unique<PauseMenu>(m_window);
        default: return std::make_unique<MainMenu>(m_window);
    }
}
