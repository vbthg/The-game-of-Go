#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "GameState.h"
#include "Button.h"
#include "IEffect.h"
#include "ResourceManager.h"

class MainMenu : public GameState
{
public:
    MainMenu(sf::RenderWindow& window);
    virtual ~MainMenu() = default;

    virtual void handleEvent(sf::Event& event) override;
    virtual GameStateType update(float deltaTime) override;
    virtual void draw() override;

private:
    void createUI();
    void createEffects();

    // --- Các hàm Callback ---
    void onNewGameClick();
    void onSavedGameClick();
    void onExitClick();

    // --- SỬA TÊN HÀM ---
    void onSettingClick(); // <-- ĐÃ SỬA
    void onAboutClick();

    // --- Biến thành viên ---
    sf::RenderWindow& m_window;
    GameStateType m_requestedState;
    sf::Sprite m_backgroundSprite;

    // --- Các nút bấm ---
    UI::Button m_NewGameBtn;
    UI::Button m_SavedGameBtn;
    UI::Button m_ExitBtn;

    // --- SỬA TÊN BIẾN ---
    UI::Button m_SettingBtn;  // <-- ĐÃ SỬA
    UI::Button m_AboutBtn;

    // --- Vector quản lý ---
    std::vector<UI::Button*> m_allButtons;
    std::vector<std::unique_ptr<IEffect>> m_persistentEffects;
    std::vector<std::unique_ptr<IEffect>> m_oneShotEffects;
};
