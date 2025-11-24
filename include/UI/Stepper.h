// include/Stepper.h
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <functional>
#include "Button.h"

namespace UI
{

class Stepper
{
public:
    /**
     * @brief Khởi tạo Stepper.
     * @param minusBtnPos Vị trí tâm của nút Minus (Nút trái).
     * @param distance Khoảng cách (chiều ngang) từ tâm nút Minus đến tâm nút Plus.
     * @param options Danh sách giá trị.
     * @param defaultIndex Chỉ số mặc định.
     */
    Stepper(sf::Vector2f minusBtnPos,
            float distance,
            const std::vector<std::string>& options,
            int defaultIndex = 0);

    void handleEvent(sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target) const;

    void setOnChange(std::function<void(int)> cb);
    int getSelectedIndex() const;
    std::string getSelectedString() const;
    void setSelectedIndex(int index);

private:
    void nextOption();
    void prevOption();
    void updateLabel();

    sf::Text m_valueLabel;
    sf::Font m_font;

    Button m_nextBtn; // Nút +
    Button m_prevBtn; // Nút -

    std::vector<std::string> m_options;
    int m_currentIndex;

    std::function<void(int)> onChange;

    // Lưu vị trí trung tâm để updateLabel dùng lại
    sf::Vector2f m_centerPosition;
};

} // namespace UI
