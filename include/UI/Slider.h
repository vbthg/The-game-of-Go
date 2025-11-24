// include/Slider.h
#pragma once

#include "Button.h"
#include <SFML/Graphics.hpp>
#include <functional>

namespace UI
{

enum class Orientation {
    Horizontal,
    Vertical
};

class Slider
{
public:
    /**
     * @brief Khởi tạo Slider Lai.
     * @param trackTexture Texture cho thanh trượt (được load từ file).
     * @param x, y Vị trí tâm.
     * @param length Chiều dài mong muốn.
     */
    Slider(Orientation orientation, const sf::Texture& trackTexture, float x, float y, float length);

    void handleEvent(sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target) const;

    void setOnValueChange(std::function<void(float)> cb);
    float getValue() const;
    void setValue(float value);

private:
    void updateThumbPosition();
    void generateThumbTexture(); // Chỉ sinh ra texture cho Thumb

    Orientation m_orientation;
    bool m_isDragging;
    float m_value;
    float m_length;
    std::function<void(float)> onValueChange;

    // Texture tự sinh cho Thumb
    sf::Texture m_generatedThumbTex;

    // Các Button
    Button m_track; // Dùng texture bên ngoài
    Button m_thumb; // Dùng texture tự sinh

    float m_thumbSize;
};

} // namespace UI
