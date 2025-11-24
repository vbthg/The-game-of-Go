// src/Stepper.cpp
#include "Stepper.h"
#include "ResourceManager.h"
#include <algorithm>

namespace UI
{

Stepper::Stepper(sf::Vector2f minusBtnPos,
                 float distance,
                 const std::vector<std::string>& options,
                 int defaultIndex) :
    m_options(options),
    m_currentIndex(defaultIndex),
    onChange(nullptr),
    // 1. Load Texture cho nút (Đảm bảo main.cpp đã load các key này)
    m_prevBtn(ResourceManager::getInstance().getTexture("stepper_minus_btn"), {0,0}, true),
    m_nextBtn(ResourceManager::getInstance().getTexture("stepper_plus_btn"), {0,0}, true)
{
    // Load font (Dùng key global_font_main cho thống nhất)
    m_font = ResourceManager::getInstance().getFont("main_font");

    // Cấu hình Label
    m_valueLabel.setFont(m_font);
    m_valueLabel.setCharacterSize(24); // Tăng size lên chút cho dễ nhìn
    m_valueLabel.setFillColor(sf::Color::Black); // Đổi sang Trắng để nổi trên nền tối

    // 2. Thiết lập vị trí các Nút
    // Nút Minus nằm ngay tại vị trí truyền vào
    m_prevBtn.setPosition(minusBtnPos);

    // Nút Plus nằm cách Minus một đoạn distance theo trục X
    m_nextBtn.setPosition({minusBtnPos.x + distance, minusBtnPos.y});

    // 3. Tính toán vị trí trung tâm cho Text
    // Trung điểm đoạn nối giữa tâm Minus và Plus
    m_centerPosition = {minusBtnPos.x + distance / 2.f, minusBtnPos.y};

    // Đặt vị trí Text vào trung điểm đó
    // (Việc căn chính giữa 'tâm chữ' sẽ làm trong updateLabel)
    m_valueLabel.setPosition(m_centerPosition);

    // Đảm bảo index hợp lệ
    if (m_currentIndex < 0) m_currentIndex = 0;
    if (m_currentIndex >= (int)m_options.size()) m_currentIndex = (int)m_options.size() - 1;

    updateLabel();

    // Gán Callback
    m_prevBtn.setOnClick([this](){ this->prevOption(); });
    m_nextBtn.setOnClick([this](){ this->nextOption(); });
}

void Stepper::handleEvent(sf::Event& event, const sf::RenderWindow& window)
{
    m_prevBtn.handleEvent(event, window);
    m_nextBtn.handleEvent(event, window);
}

void Stepper::update(const sf::RenderWindow& window)
{
    m_prevBtn.update(window);
    m_nextBtn.update(window);
}

void Stepper::draw(sf::RenderTarget& target) const
{
    target.draw(m_valueLabel);
    m_prevBtn.draw(target);
    m_nextBtn.draw(target);
}

void Stepper::setOnChange(std::function<void(int)> cb) { onChange = cb; }
int Stepper::getSelectedIndex() const { return m_currentIndex; }
std::string Stepper::getSelectedString() const {
    if (m_options.empty()) return "";
    return m_options[m_currentIndex];
}

void Stepper::setSelectedIndex(int index)
{
    if (index >= 0 && index < (int)m_options.size()) {
        m_currentIndex = index;
        updateLabel();
        if (onChange) onChange(m_currentIndex);
    }
}

void Stepper::prevOption()
{
    if (m_options.empty()) return;
    m_currentIndex = (m_currentIndex - 1 + m_options.size()) % m_options.size();
    updateLabel();
    if (onChange) onChange(m_currentIndex);
}

void Stepper::nextOption()
{
    if (m_options.empty()) return;
    m_currentIndex = (m_currentIndex + 1) % m_options.size();
    updateLabel();
    if (onChange) onChange(m_currentIndex);
}

void Stepper::updateLabel()
{
    if (m_options.empty()) return;
    m_valueLabel.setString(m_options[m_currentIndex]);

    // [QUAN TRỌNG] Căn chỉnh Origin về chính giữa tâm chữ
    sf::FloatRect bounds = m_valueLabel.getLocalBounds();

    // Công thức: left + width/2, top + height/2
    // Điều này giúp khi setPosition ở m_centerPosition, chữ sẽ nằm cân đối hoàn hảo
    m_valueLabel.setOrigin(
        bounds.left + bounds.width / 2.f,
        bounds.top + bounds.height / 2.f
    );

    // Đặt lại vị trí (đề phòng trường hợp bị trôi, dù không cần thiết nếu logic chuẩn)
    m_valueLabel.setPosition(m_centerPosition);
}

} // namespace UI
