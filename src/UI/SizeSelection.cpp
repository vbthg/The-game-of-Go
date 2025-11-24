// src/SizeSelection.cpp
#include "SizeSelection.h"
#include <iostream>
#include <cmath>

// --- CẤU HÌNH HẰNG SỐ ---
const float SCALE_SIZE_BTN = 1.08f; // Tỉ lệ phóng to cho nút Kích thước
const float SCALE_DIFF_BTN = 1.08f; // Tỉ lệ phóng to cho nút Độ khó (có thể chỉnh khác nếu muốn)
const float ANIM_SPEED     = 15.0f; // Tốc độ hiệu ứng

const sf::Color COLOR_SELECTED   = sf::Color(255, 255, 255); // Trắng sáng
const sf::Color COLOR_UNSELECTED = sf::Color(120, 120, 120); // Xám tối

SizeSelection::SizeSelection(sf::RenderWindow& window, GameMode mode) :
    m_window(window),
    m_requestedState(GameStateType::NoChange),
    m_background(ResourceManager::getInstance().getTexture("sizeselection_background")),
    m_currentMode(mode),
    m_selectedSize(19), // Mặc định
    m_selectedDiff(AiDifficulty::Easy), // Mặc định

    // Khởi tạo các nút (Cần load texture tương ứng trong main.cpp)
    m_9x9Btn(ResourceManager::getInstance().getTexture("sizeselection_9x9_btn"),     {396.f, 244.f}, true),
    m_13x13Btn(ResourceManager::getInstance().getTexture("sizeselection_13x13_btn"), {800.f, 244.f}, true),
    m_19x19Btn(ResourceManager::getInstance().getTexture("sizeselection_19x19_btn"), {1190.f, 244.f}, true),

    // m_easyBtn -> Novice
    m_easyBtn(ResourceManager::getInstance().getTexture("sizeselection_novice_btn"),   {491.f, 545.f}, true),
    // m_medBtn -> Adept
    m_medBtn(ResourceManager::getInstance().getTexture("sizeselection_adept_btn"),     {800.f, 545.f}, true),
    // m_hardBtn -> Master
    m_hardBtn(ResourceManager::getInstance().getTexture("sizeselection_master_btn"),   {1109.f, 545.f}, true),

    m_playBtn(ResourceManager::getInstance().getTexture("sizeselection_apply_btn"),  {800.f, 810.f}, true),
    m_backBtn(ResourceManager::getInstance().getTexture("sizeselection_back_btn"),    {62.f, 62.f}, true),

    m_sizeTextBg(ResourceManager::getInstance().getTexture("sizeselection_text_background")),
    m_diffTextBg(ResourceManager::getInstance().getTexture("sizeselection_text_background"))
{
    sf::FloatRect bounds = m_sizeTextBg.getLocalBounds();
    m_sizeTextBg.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    bounds = m_diffTextBg.getLocalBounds();
    m_diffTextBg.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    createUI();
}

void SizeSelection::createUI()
{
    auto& font = ResourceManager::getInstance().getFont("title_font");

    // 1. Label & Group Size
    m_labelSize.setFont(font);
    m_labelSize.setString("Board Size");

    sf::FloatRect bSize = m_labelSize.getLocalBounds();
    m_labelSize.setOrigin(bSize.left + bSize.width / 2.f, bSize.top + bSize.height / 2.f);

    m_labelSize.setPosition(151.f, 244.f); // Căn chỉnh tùy ý

    m_sizeTextBg.setPosition(151.f, 244.f);

    m_9x9Btn.setOnClick([this](){ on9x9Click(); });
    m_13x13Btn.setOnClick([this](){ on13x13Click(); });
    m_19x19Btn.setOnClick([this](){ on19x19Click(); });

    // Đưa vào nhóm Size
    m_groupSizeBtns = { &m_9x9Btn, &m_13x13Btn, &m_19x19Btn };

    // 2. Label & Group Difficulty (Nếu là PvE)
    if (m_currentMode == GameMode::PlayerVsAI) {
        m_labelDiff.setFont(font);
        m_labelDiff.setString("Difficulty");

        bSize = m_labelDiff.getLocalBounds();
        m_labelDiff.setOrigin(bSize.left + bSize.width / 2.f, bSize.top + bSize.height / 2.f);


        m_labelDiff.setPosition(151.f, 545.f);

        m_diffTextBg.setPosition(151.f, 545.f);

        m_easyBtn.setOnClick([this](){ onEasyClick(); });
        m_medBtn.setOnClick([this](){ onMedClick(); });
        m_hardBtn.setOnClick([this](){ onHardClick(); });

        // Đưa vào nhóm Diff
        m_groupDiffBtns = { &m_easyBtn, &m_medBtn, &m_hardBtn };
    }

    // 3. Nút Điều khiển
    auto playBounce = std::make_unique<UI::ScaleEffect>(m_playBtn.getSprite(), 0.f, 0.15f, 1.15f);
    m_playBtn.setOnClick([this, e = playBounce.get()](){ e->trigger(); onPlayClick(); });
    m_effects.push_back(std::move(playBounce));

    m_backBtn.setOnClick([this](){ onBackClick(); });

    // 4. Tổng hợp tất cả nút tương tác (để check con trỏ chuột)
    m_allInteractiveBtns = m_groupSizeBtns;
    if (m_currentMode == GameMode::PlayerVsAI) {
        m_allInteractiveBtns.insert(m_allInteractiveBtns.end(), m_groupDiffBtns.begin(), m_groupDiffBtns.end());
    }
    m_allInteractiveBtns.push_back(&m_playBtn);
    m_allInteractiveBtns.push_back(&m_backBtn);
}

void SizeSelection::handleEvent(sf::Event& event)
{
    // Xử lý sự kiện cho tất cả nút
    for (auto* btn : m_allInteractiveBtns) {
        btn->handleEvent(event, m_window);
    }
}

GameStateType SizeSelection::update(float deltaTime)
{
    // 1. Update trạng thái nút cơ bản
    for (auto* btn : m_allInteractiveBtns) {
        btn->update(m_window);
    }

    // 2. Xử lý hiệu ứng hình ảnh (Scale + Color) - LOGIC CHÍNH
    updateButtonVisuals(deltaTime);

    // 3. Xử lý Con trỏ chuột (Hover -> Hand)
    bool anyHover = false;
    for (auto* btn : m_allInteractiveBtns) {
        if (btn->isHoveredAndInteractive()) {
            anyHover = true;
            break;
        }
    }
    if (anyHover) m_window.setMouseCursor(ResourceManager::getInstance().getCursor("cursor_hand"));
    else m_window.setMouseCursor(ResourceManager::getInstance().getCursor("cursor_arrow"));

    // 4. Hiệu ứng nảy (Play/Back)
    for (auto& effect : m_effects) effect->update(deltaTime);

    GameStateType state = m_requestedState;
    m_requestedState = GameStateType::NoChange;
    return state;
}

void SizeSelection::draw()
{
    m_window.draw(m_background);
    m_window.draw(m_sizeTextBg);
    m_window.draw(m_labelSize);

    for (auto* btn : m_groupSizeBtns) btn->draw(m_window);

    if (m_currentMode == GameMode::PlayerVsAI) {
        m_window.draw(m_diffTextBg);
        m_window.draw(m_labelDiff);
        for (auto* btn : m_groupDiffBtns) btn->draw(m_window);
    }

    m_playBtn.draw(m_window);
    m_backBtn.draw(m_window);
}

// --- LOGIC HIỆU ỨNG (LERP & TINT) ---

float SizeSelection::lerp(float start, float end, float speed, float dt)
{
    return start + (end - start) * speed * dt;
}

void SizeSelection::updateButtonVisuals(float deltaTime)
{
    // --- 1. Xử lý Nhóm SIZE ---
    // Mảng giá trị tương ứng với thứ tự trong m_groupSizeBtns
    int sizes[] = {9, 13, 19};

    for (size_t i = 0; i < m_groupSizeBtns.size(); ++i)
    {
        UI::Button* btn = m_groupSizeBtns[i];
        sf::Sprite& sprite = btn->getSprite();
        bool isSelected = (m_selectedSize == sizes[i]);

        // A. Scale (Dùng hằng số SCALE_SIZE_BTN)
        float targetScale = isSelected ? SCALE_SIZE_BTN : 1.0f;
        // Nếu đang hover mà KHÔNG được chọn, ta cũng có thể scale nhẹ (vd 1.02) nếu thích
        // nhưng yêu cầu của bạn là chỉ nút chọn mới to.

        float currentScale = sprite.getScale().x;
        float newScale = lerp(currentScale, targetScale, ANIM_SPEED, deltaTime);
        sprite.setScale(newScale, newScale);

        // B. Color (Tối đi nếu không chọn)
        // Lưu ý: Button::update đã set màu (Hover/Normal). Ta cần ghi đè nó.
        if (isSelected) {
            sprite.setColor(COLOR_SELECTED); // Sáng trưng
        } else {
            sprite.setColor(COLOR_UNSELECTED); // Tối đi
        }
    }

    // --- 2. Xử lý Nhóm DIFFICULTY (Nếu có) ---
    if (m_currentMode == GameMode::PlayerVsAI)
    {
        AiDifficulty diffs[] = {AiDifficulty::Easy, AiDifficulty::Medium, AiDifficulty::Hard};

        for (size_t i = 0; i < m_groupDiffBtns.size(); ++i)
        {
            UI::Button* btn = m_groupDiffBtns[i];
            sf::Sprite& sprite = btn->getSprite();
            bool isSelected = (m_selectedDiff == diffs[i]);

            // A. Scale (Dùng hằng số SCALE_DIFF_BTN)
            float targetScale = isSelected ? SCALE_DIFF_BTN : 1.0f;

            float currentScale = sprite.getScale().x;
            float newScale = lerp(currentScale, targetScale, ANIM_SPEED, deltaTime);
            sprite.setScale(newScale, newScale);

            // B. Color
            if (isSelected) sprite.setColor(COLOR_SELECTED);
            else sprite.setColor(COLOR_UNSELECTED);
        }
    }
}

// --- Callbacks ---
void SizeSelection::on9x9Click()   { m_selectedSize = 9; }
void SizeSelection::on13x13Click() { m_selectedSize = 13; }
void SizeSelection::on19x19Click() { m_selectedSize = 19; }

void SizeSelection::onEasyClick()  { m_selectedDiff = AiDifficulty::Easy; }
void SizeSelection::onMedClick()   { m_selectedDiff = AiDifficulty::Medium; }
void SizeSelection::onHardClick()  { m_selectedDiff = AiDifficulty::Hard; }

void SizeSelection::onPlayClick() { m_requestedState = GameStateType::GamePlay; }
void SizeSelection::onBackClick() { m_requestedState = GameStateType::NewGame; }

int SizeSelection::getSelectedSize() const { return m_selectedSize; }
AiDifficulty SizeSelection::getSelectedDifficulty() const { return m_selectedDiff; }
