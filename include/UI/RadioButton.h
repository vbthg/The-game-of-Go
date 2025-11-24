// include/RadioButton.h
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>
#include "Button.h"

namespace UI
{

class RadioGroup
{
public:
    /**
     * @brief Khởi tạo RadioGroup (Không Title, Không Font, Không Texture ngoài)
     * @param numOptions Số lượng nút chọn.
     * @param position Vị trí bắt đầu (Góc trên trái của nút đầu tiên).
     * @param spacing Khoảng cách giữa các tâm nút.
     */
    RadioGroup(int numOptions,
               sf::Vector2f position,
               float spacing);

    void handleEvent(sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target) const;

    void setOnChange(std::function<void(int)> cb);
    int getSelectedIndex() const;
    void setSelectedIndex(int index);

private:
    void onOptionClicked(int index);
    void generateButtonTexture(); // Hàm tự vẽ

    int m_activeIndex;
    std::vector<std::unique_ptr<Button>> m_buttons;
    std::function<void(int)> onChange;

    // Texture tự sinh
    sf::Texture m_generatedBtnTexture;

    // (Đã xóa m_title và m_font)
};

} // namespace UI
