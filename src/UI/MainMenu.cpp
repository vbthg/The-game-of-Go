#include "MainMenu.h"
#include "ResourceManager.h"
#include "ScaleEffect.h"     // Cần cho hiệu ứng
#include <memory>            // Cần cho std::make_unique
#include <algorithm>         // Cần cho std::remove_if
#include <functional>        // Cần cho std::function

/**
 * @brief Hàm khởi tạo (Constructor) của MainMenu
 */
MainMenu::MainMenu(sf::RenderWindow& window) :
    // --- DANH SÁCH KHỞI TẠO ---
    m_window(window),
    m_requestedState(GameStateType::NoChange),
    m_backgroundSprite(ResourceManager::getInstance().getTexture("mainmenu_background")),

    // 3 nút chính
    m_NewGameBtn(ResourceManager::getInstance().getTexture("mainmenu_newgame_btn"), {476.f, 660.f}, true),
    m_SavedGameBtn(ResourceManager::getInstance().getTexture("mainmenu_savedgame_btn"), {800.f, 660.f}, true),
    m_SettingBtn(ResourceManager::getInstance().getTexture("mainmenu_setting_btn"), {1124.f, 660.f}, true),

    // 2 nút phụ (ở góc)
    m_ExitBtn(ResourceManager::getInstance().getTexture("mainmenu_quit_btn"), {1543.f, 57.f}, true),
    m_AboutBtn(ResourceManager::getInstance().getTexture("mainmenu_about_btn"), {1423.f, 60.f}, true)
{
    // --- THÂN HÀM KHỞI TẠO ---

    createUI();
    createEffects();

    // Đổ con trỏ của TẤT CẢ 5 nút vào vector helper
    m_allButtons.push_back(&m_NewGameBtn);
    m_allButtons.push_back(&m_SavedGameBtn);
    m_allButtons.push_back(&m_ExitBtn);
    m_allButtons.push_back(&m_SettingBtn);
    m_allButtons.push_back(&m_AboutBtn);
}


/**
 * @brief Xử lý Input
 */
void MainMenu::handleEvent(sf::Event& event)
{
    for (auto* p : m_allButtons)
    {
        p->handleEvent(event, m_window);
    }
}

/**
 * @brief Cập nhật Logic (60 lần/giây)
 */
GameStateType MainMenu::update(float deltaTime)
{
    // Cập nhật các hiệu ứng vĩnh viễn
    for (auto &effect : m_persistentEffects)
    {
        effect->update(deltaTime);
    }

    // Cập nhật và dọn dẹp các hiệu ứng dùng 1 lần
    for (auto &effect : m_oneShotEffects)
    {
        effect->update(deltaTime);
    }
    m_oneShotEffects.erase(
        std::remove_if(
            m_oneShotEffects.begin(),
            m_oneShotEffects.end(),
            [](const auto& effect) { return effect->isFinished(); }
        ),
        m_oneShotEffects.end()
    );

    // Cập nhật trạng thái trực quan của các nút (hover/pressed)
    for (auto* p : m_allButtons)
    {
        p->update(m_window);
    }

    // Báo cáo yêu cầu chuyển state (nếu có) cho lớp Game
    GameStateType stateToReturn = m_requestedState;
    m_requestedState = GameStateType::NoChange; // Reset lại ngay
    return stateToReturn;
}

/**
 * @brief Vẽ
 */
void MainMenu::draw()
{
    m_window.draw(m_backgroundSprite);

    // Vẽ tất cả 5 nút
    for (auto* p : m_allButtons)
    {
        p->draw(m_window);
    }
}

/**
 * @brief Cài đặt UI (gán logic cho nút)
 */
void MainMenu::createUI()
{
    // --- Nút New Game ---
    // SỬA: Phải truyền Sprite, không phải Button
    auto NewGameBounce = std::make_unique<UI::ScaleEffect>(m_NewGameBtn.getSprite(), 0.f, 0.15f, 1.15f);
    IEffect* NewGame_BouncePtr = NewGameBounce.get();
    m_NewGameBtn.setOnClick([this, NewGame_BouncePtr]() {
        NewGame_BouncePtr->trigger();
        onNewGameClick();
    });
    m_persistentEffects.push_back(std::move(NewGameBounce));

    // --- Nút Saved Game ---
    // SỬA: Phải truyền Sprite
    auto SavedGameBounce = std::make_unique<UI::ScaleEffect>(m_SavedGameBtn.getSprite(), 0.f, 0.15f, 1.15f);
    IEffect* SavedGame_BouncePtr = SavedGameBounce.get();
    m_SavedGameBtn.setOnClick([this, SavedGame_BouncePtr]() {
        SavedGame_BouncePtr->trigger();
        onSavedGameClick();
    });
    m_persistentEffects.push_back(std::move(SavedGameBounce));

    // --- Nút Exit ---
    // SỬA: Phải truyền Sprite
    auto ExitBounce = std::make_unique<UI::ScaleEffect>(m_ExitBtn.getSprite(), 0.f, 0.15f, 1.15f);
    IEffect* Exit_BouncePtr = ExitBounce.get();
    m_ExitBtn.setOnClick([this, Exit_BouncePtr]() {
        Exit_BouncePtr->trigger();
        onExitClick();
    });
    m_persistentEffects.push_back(std::move(ExitBounce));

    // --- Nút Settings ---
    // SỬA: Phải truyền Sprite
    auto SettingBounce = std::make_unique<UI::ScaleEffect>(m_SettingBtn.getSprite(), 0.f, 0.15f, 1.15f);
    IEffect* Setting_BouncePtr = SettingBounce.get();
    m_SettingBtn.setOnClick([this, Setting_BouncePtr]() {
        Setting_BouncePtr->trigger();
        this->onSettingClick();
    });
    m_persistentEffects.push_back(std::move(SettingBounce));

    // --- Nút About ---
    // SỬA: Phải truyền Sprite
    auto AboutBounce = std::make_unique<UI::ScaleEffect>(m_AboutBtn.getSprite(), 0.f, 0.15f, 1.15f);
    IEffect* About_BouncePtr = AboutBounce.get();
    m_AboutBtn.setOnClick([this, About_BouncePtr]() {
        About_BouncePtr->trigger();
        onAboutClick();
    });
    m_persistentEffects.push_back(std::move(AboutBounce));
}

/**
 * @brief Tạo các hiệu ứng "màu mè" (xuất hiện)
 */
void MainMenu::createEffects()
{
    // --- Nút New Game ---
    // SỬA: Phải truyền Sprite
    auto NewGameGrow = std::make_unique<UI::ScaleEffect>(m_NewGameBtn.getSprite(), 0.3f, 0.f, 1.f);
    NewGameGrow->pop_init();
    m_oneShotEffects.push_back(std::move(NewGameGrow));

    // --- Nút Saved Game ---
    // SỬA: Phải truyền Sprite
    auto SavedGameGrow = std::make_unique<UI::ScaleEffect>(m_SavedGameBtn.getSprite(), 0.3f, 0.f, 1.f);
    SavedGameGrow->pop_init();
    m_oneShotEffects.push_back(std::move(SavedGameGrow));

    // --- Nút Exit ---
    // SỬA: Phải truyền Sprite
    auto ExitGrow = std::make_unique<UI::ScaleEffect>(m_ExitBtn.getSprite(), 0.3f, 0.f, 1.f);
    ExitGrow->pop_init();
    m_oneShotEffects.push_back(std::move(ExitGrow));

    // --- Nút Settings ---
    // SỬA: Phải truyền Sprite
    auto SettingGrow = std::make_unique<UI::ScaleEffect>(m_SettingBtn.getSprite(), 0.3f, 0.f, 1.f);
    SettingGrow->pop_init();
    m_oneShotEffects.push_back(std::move(SettingGrow));

    // --- Nút About ---
    // SỬA: Phải truyền Sprite
    auto AboutGrow = std::make_unique<UI::ScaleEffect>(m_AboutBtn.getSprite(), 0.3f, 0.f, 1.f);
    AboutGrow->pop_init();
    m_oneShotEffects.push_back(std::move(AboutGrow));
}

// --- Các hàm Callback (Logic của nút) ---

void MainMenu::onNewGameClick()
{
    m_requestedState = GameStateType::NewGame;
}

void MainMenu::onSavedGameClick()
{
    m_requestedState = GameStateType::SavedGame;
}

void MainMenu::onExitClick()
{
    m_requestedState = GameStateType::Quit;
}

void MainMenu::onSettingClick()
{
    m_requestedState = GameStateType::Settings;
}

void MainMenu::onAboutClick()
{
    m_requestedState = GameStateType::About;
}
