#pragma once
#include <SFML/Graphics.hpp> // <-- ĐÃ THÊM
#include "IEffect.h"
// #include "Button.h" // <-- ĐÃ XÓA
#include <cmath>

#ifndef M_PI
    #define M_PI 3.14159265358979323846f
#endif

/**
 * @class ScaleEffect
 * @brief Quản lý hiệu ứng co giãn DỰA TRÊN THỜI GIAN cho một sf::Sprite.
 * ... (các chú thích khác giữ nguyên) ...
 */

namespace UI
{

class ScaleEffect: public IEffect
{
public:
    /**
     * @brief Hàm khởi tạo (Constructor).
     * @param target Tham chiếu đến đối tượng sf::Sprite sẽ bị ảnh hưởng.
     * ... (các tham số khác giữ nguyên) ...
     */
    // SỬA: Đổi Button& thành sf::Sprite&
    ScaleEffect(sf::Sprite& target, float growDuration, float popDuration, float popAmount);

    /**
     * @brief Kích hoạt chuỗi hiệu ứng "XUẤT HIỆN" (0.0 -> x -> 1.0).
     */
    void pop_init();

    /**
     * @brief Kích hoạt chuỗi hiệu ứng "NHẤN" (1.0 -> x -> 1.0).
     */
    void bounce_init();

    /**
     * @brief Cập nhật trạng thái hiệu ứng (PHẢI GỌI MỖI KHUNG HÌNH).
     */
    void update(float deltaTime) override;

    /**
     * @brief Kích hoạt hiệu ứng "nhấn" (bounce).
     */
    void trigger() override;

    /**
     * @brief Kiểm tra xem hiệu ứng đã hoàn thành hay chưa.
     */
    bool isFinished() const override;

    /**
     * @brief Cho phép thay đổi độ "nảy" ('x') một cách linh hoạt.
     */
    void setPopAmount(float amount);

private:
    // --- Biến nội bộ (Private Members) ---

    // 1. Máy trạng thái (State Machine)
    enum class State
    {
        IDLE,
        GROWING,
        POPPING,
        SETTLING
    };
    State m_state;

    // 2. Đối tượng mục tiêu
    // SỬA: Đổi Button& thành sf::Sprite&
    sf::Sprite& m_target;

    // (Các biến 3, 4, 5 giữ nguyên)
    // 3. Các thông số thời gian
    float m_growDuration;
    float m_popDuration;
    float m_popAmount;

    // 4. Biến quản lý trạng thái hiện tại
    float m_elapsedTime;
    float m_currentDuration;
    float m_startScale;
    float m_targetScale;

    // 5. Hằng số
    const float m_finalScale = 1.0f; // Kích thước chuẩn cuối cùng
};

} // namespace UI
