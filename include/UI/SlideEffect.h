#pragma once

#include <SFML/Graphics.hpp>

// #include "Button.h" // <-- XÓA BỎ: Không cần thiết nữa
#include "IEffect.h" // <-- Giữ lại (Interface)

// (Xóa bớt include không cần thiết như <functional>, <string>)

namespace UI
{
/**
 * @class SlideEffect
 * @brief Một hiệu ứng "tổng quát" (general-purpose)
 * di chuyển một sf::Sprite từ A đến B.
 */
class SlideEffect: public IEffect
{
public:
    /**
     * @brief Hàm khởi tạo
     * @param target Sprite (ảnh) mục tiêu cần di chuyển.
     * @param startPos Vị trí bắt đầu.
     * @param slideDuration Tổng thời gian trượt (giây).
     */
    // SỬA: Đổi Button& thành sf::Sprite&
    SlideEffect(sf::Sprite& target,
                sf::Vector2f startPos,
                const float& slideDuration);

    void update(float deltaTime) override;

    bool isFinished() const override;

private:
    // SỬA: Đổi Button& thành sf::Sprite&
    sf::Sprite& m_target; // Mục tiêu (Sprite) để di chuyển

    sf::Vector2f m_startPos;
    sf::Vector2f m_endPos; // Vị trí kết thúc (được lấy từ vị trí ban đầu của sprite)

    float m_slideDuration;
    float m_elapsedTime;
    bool m_isFinished;
};


} // namespace UI
