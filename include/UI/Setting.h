// include/Setting.h
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "GameState.h"
#include "Button.h"
#include "IEffect.h"
#include "ResourceManager.h"
#include "Slider.h"
#include "Stepper.h"
#include "RadioButton.h"

class Setting : public GameState
{
public:
    /**
     * @brief Constructor
     * @param backState Trạng thái sẽ quay về khi bấm nút Back (mặc định là GoBack).
     */
    Setting(sf::RenderWindow& window, GameStateType backState = GameStateType::GoBack);
    virtual ~Setting() = default;

    // --- 3 hàm bắt buộc ---
    virtual void handleEvent(sf::Event& event) override;
    virtual GameStateType update(float deltaTime) override;
    virtual void draw() override;



private:
    void createUI();
    void loadSetting();
    void saveSetting();

    // --- Callbacks ---
    void onApplyClick();
    void onBackClick();

    void onMusicVolumeChange(float value);
    void onSfxVolumeChange(float value);

    void onStoneThemeChange(int index);
    void onMusicThemeChange(int index);
    void onBoardThemeChange(int index);

    // Stepper trả về int (index)
    void onTimeLimitChange(int index);
    void onKomiChange(int index);

    // --- Biến thành viên ---
    sf::RenderWindow& m_window;
    GameStateType m_requestedState;
    GameStateType m_backState; // Lưu trạng thái quay về (PauseMenu hoặc MainMenu)

    sf::Sprite m_backgroundSprite;

    // RenderTexture (để vẽ overlay mượt mà)
    sf::RenderTexture m_renderTexture;
    sf::Sprite m_renderSprite;

    // Nút điều khiển
    UI::Button m_applyBtn;
    UI::Button m_backBtn;

    // Linh kiện UI
    std::unique_ptr<UI::Slider> m_musicSlider;
    std::unique_ptr<UI::Slider> m_sfxSlider;

    std::unique_ptr<UI::RadioGroup> m_stoneTheme;
    std::unique_ptr<UI::RadioGroup> m_musicTheme;
    std::unique_ptr<UI::RadioGroup> m_boardTheme;

    std::unique_ptr<UI::Stepper> m_timeLimit;
    std::unique_ptr<UI::Stepper> m_komiPoints;

    // Hiệu ứng nút bấm
    std::vector<std::unique_ptr<IEffect>> m_persistentEffects;
};
