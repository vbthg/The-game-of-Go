#include "SlideEffect.h"
#include <SFML/Graphics.hpp>
// #include "Button.h" // <-- XÓA BỎ

#include <cmath> // Dùng cho sin và acos
// (Xóa bớt include không cần thiết)

namespace UI
{

/**
 * @brief Hàm khởi tạo
 * @param target Sprite (ảnh) mục tiêu cần di chuyển.
 * @param startPos Vị trí bắt đầu.
 * @param slideDuration Tổng thời gian trượt (giây).
 */
// SỬA: Đổi Button& thành sf::Sprite&
SlideEffect::SlideEffect(sf::Sprite& target,
            sf::Vector2f startPos,
            const float& slideDuration):

                // SỬA: Gán sf::Sprite&
                m_target(target),
                m_startPos(startPos),
                // KHÔNG SỬA: sf::Sprite cũng có getPosition()
                m_endPos(target.getPosition()),
                m_slideDuration(slideDuration),
                m_elapsedTime(0.f),
                m_isFinished(false)
                {
                    // KHÔNG SỬA: sf::Sprite cũng có setPosition()
                    m_target.setPosition(m_startPos);
                }


void SlideEffect::update(float deltaTime)
{
    // Giữ nguyên logic của bạn
    if(SlideEffect::isFinished()) return;

    m_elapsedTime += deltaTime;
    if(m_elapsedTime > m_slideDuration)
    {
        m_elapsedTime = m_slideDuration;
        m_isFinished = true; // Đặt cờ isFinished ở đây (an toàn hơn)
    }

    // Tính toán tỉ lệ
    float Ratio = m_elapsedTime / m_slideDuration;
    // Áp dụng Easing (Sine-out)
    float easedRatio = sin(Ratio * (acos(-1) / 2.f)); // acos(-1) là số PI

    // Tính toán vị trí mới
    float x = m_startPos.x + easedRatio * (m_endPos.x - m_startPos.x);
    float y = m_startPos.y + easedRatio * (m_endPos.y - m_startPos.y);

    // KHÔNG SỬA: m_target giờ là Sprite, và nó có setPosition()
    m_target.setPosition(sf::Vector2f(x, y));

    // (Đã chuyển lên trên)
    // if(Ratio == 1.f) m_isFinished = true;

    // Đảm bảo nó dừng ở đúng vị trí cuối
    if (m_isFinished)
    {
        m_target.setPosition(m_endPos);
    }
}

bool SlideEffect::isFinished() const
{
    return m_isFinished;
}

} // namespace UI
