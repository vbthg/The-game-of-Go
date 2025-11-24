// include/UI/BoardBreathEffect.h
#pragma once

#include <cmath> // Dùng cho acos

namespace UI
{

/**
 * @brief Lớp quản lý hiệu ứng "hô hấp" cho TOÀN BỘ bàn cờ.
 * Lớp này chỉ có MỘT thực thể, được sở hữu bởi GamePlay.
 * Nó tuân theo phong cách đặt tên của SlideEffect.
 */
class BoardBreathEffect
{
public:
    /**
     * @param speed Tốc độ "hô hấp" (ví dụ: 1.5f)
     * @param amplitude Biên độ (ví dụ: 0.02f, tức là 2%)
     * @param phaseOffset Độ lệch pha giữa các quân cờ (ví dụ: 0.4f)
     */
    BoardBreathEffect(float speed, float amplitude, float phaseOffset);

    /**
     * @brief Cập nhật đồng hồ thời gian nội bộ, giống như SlideEffect::update
     */
    void update(float deltaTime);

    /**
     * @brief Tính toán scale cuối cùng cho một quân cờ cụ thể
     * @param x Tọa độ x của quân cờ (0-18)
     * @param y Tọa độ y của quân cờ (0-18)
     * @param baseScale Tỷ lệ scale gốc (đã tính theo m_cellSpacing)
     * @return Tỷ lệ scale cuối cùng (đã áp dụng hiệu ứng "hô hấp")
     */
    float getScaleForStone(int x, int y, float baseScale) const;

private:
    float m_elapsedTime; // Tên biến giống hệt SlideEffect
    float m_breathSpeed;
    float m_breathAmplitude;
    float m_phaseOffset;
};

} // namespace UI
