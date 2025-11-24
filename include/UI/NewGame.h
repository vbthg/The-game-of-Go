// include/NewGame.h
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "GameState.h" // Contains GameMode enum
#include "Button.h"
#include "IEffect.h"
#include "ResourceManager.h"

/**
 * @class NewGame
 * @brief Screen for selecting Game Mode (PvP or PvAI).
 */
class NewGame : public GameState
{
public:
    NewGame(sf::RenderWindow& window);
    virtual ~NewGame() = default;

    virtual void handleEvent(sf::Event& event) override;
    virtual GameStateType update(float deltaTime) override;
    virtual void draw() override;

    // Getter for Game.cpp
    GameMode getSelectedGameMode() const;

private:
    void createUI();
    void createEffects();

    // Callbacks
    void onpvpClick();
    void onpvbotClick();
    void onbackClick();

    sf::RenderWindow& m_window;
    GameStateType m_requestedState;
    sf::Sprite m_backgroundSprite;

    // Buttons
    UI::Button m_pvpBtn;
    UI::Button m_pvbotBtn;
    UI::Button m_backBtn;

    // Data
    GameMode m_selectedMode;

    // Helpers
    std::vector<UI::Button*> m_allButtons;
    std::vector<std::unique_ptr<IEffect>> m_persistentEffects;
    std::vector<std::unique_ptr<IEffect>> m_oneShotEffects;
};
