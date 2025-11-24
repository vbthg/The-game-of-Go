#include "ScaleEffect.h"
#include <SFML/Graphics.hpp>
// #include "Button.h" // <-- ĐÃ XÓA

#include <functional>
#include <string>
#include <cmath>
#include <algorithm>

namespace UI
{

// SỬA: Đổi Button& thành sf::Sprite&
ScaleEffect::ScaleEffect(sf::Sprite& target, float growDuration, float popDuration, float popAmount):
    m_target(target), // <-- Gán sf::Sprite&
    m_growDuration(growDuration),
    m_popDuration(popDuration),
    m_popAmount(popAmount),
    m_elapsedTime(0.f),
    m_currentDuration(0.f),
    m_startScale(0.f), // Mặc định ban đầu
    m_state(State::IDLE),
    m_targetScale(1.f) // Mặc định ban đầu
{
    // Đặt scale ban đầu của target về 1.0f (trạng thái nghỉ)
    // (Vì startScale/targetScale trong constructor chỉ là giá trị tạm)
    m_target.setScale(1.f, 1.f);
}


void ScaleEffect::pop_init()
{
    m_state = State::GROWING;
    m_elapsedTime = 0.f;
    m_currentDuration = m_growDuration;
    m_startScale = 0.f;
    m_targetScale = 1.f;

    // Áp dụng scale ban đầu (0.0) ngay lập tức
    m_target.setScale(0.f, 0.f);
}

void ScaleEffect::bounce_init()
{
    // Sửa lỗi: Nếu đang chạy hiệu ứng khác, không cho bounce
    if (m_state != State::IDLE) return;

    m_state = State::POPPING;
    m_elapsedTime = 0.f;
    m_currentDuration = m_popDuration;
    m_startScale = 1.f; // Bắt đầu từ scale hiện tại (1.0)
    m_targetScale = m_popAmount;
}

void ScaleEffect::update(float deltaTime)
{
    // Dòng này của bạn bị sai logic:
     if(m_startScale == m_finalScale) m_state = State::IDLE; ///

    // Sửa thành:
    // Nếu đang nghỉ (IDLE), không làm gì cả
    if(isFinished()) return;

    m_elapsedTime += deltaTime;

    // Kẹp (clamp) thời gian
    if(m_elapsedTime > m_currentDuration)
    {
        m_elapsedTime = m_currentDuration;
    }

    float Ratio = 0.f;
    // Tránh chia cho 0 nếu duration là 0
    if (m_currentDuration > 0.f)
    {
        Ratio = m_elapsedTime / m_currentDuration;
    }

    // Easing (Sine-out)
    float easedRatio = sin(Ratio * (M_PI / 2.f)); // Dùng M_PI
    float m_currentScale = m_startScale + (m_targetScale - m_startScale) * easedRatio;

    // KHÔNG SỬA: m_target giờ là Sprite, và nó có setScale()
    m_target.setScale(m_currentScale, m_currentScale);

    // Khi giai đoạn hiện tại kết thúc
    if(Ratio >= 1.f)
    {
        switch(m_state)
        {
        case State::GROWING:
            // Giai đoạn 1 (0 -> 1) xong, chuyển sang Giai đoạn 2 (1 -> x)
            m_state = State::POPPING;
            m_elapsedTime = 0.f;
            m_currentDuration = m_popDuration;
            m_startScale = 1.f;
            m_targetScale = m_popAmount;
            break;

        case State::POPPING:
            // Giai đoạn 2 (1 -> x) xong, chuyển sang Giai đoạn 3 (x -> 1)
            m_state = State::SETTLING;
            m_elapsedTime = 0.f;
            m_currentDuration = m_popDuration;
            m_startScale = m_popAmount;
            m_targetScale = 1.f; // m_finalScale
            break;

        case State::SETTLING:
            // Giai đoạn 3 (x -> 1) xong, quay về nghỉ (IDLE)
            m_state = State::IDLE;
            m_elapsedTime = 0.f;
            m_currentDuration = 0.f;
            m_startScale = 1.f; // Trạng thái nghỉ
            m_targetScale = 1.f; // Trạng thái nghỉ

            // Đảm bảo nó dừng CHÍNH XÁC ở 1.0
            m_target.setScale(1.f, 1.f);
            break;

        case State::IDLE:
            // Không làm gì
            break;
        }
    }
}

void ScaleEffect::trigger()
{
    // Kích hoạt hiệu ứng "nảy" (1.0 -> x -> 1.0)
    bounce_init();
}

bool ScaleEffect::isFinished() const
{
    return m_state == State::IDLE;
}

void ScaleEffect::setPopAmount(float amount)
{
    m_popAmount = amount;
}

} // namespace UI
