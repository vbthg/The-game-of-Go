#pragma once

#include <SFML/Graphics.hpp>
#include <functional> // Dùng cho std::function
#include <string>

// (Không cần include "IEffect.h" nữa
// vì Button không còn quản lý hiệu ứng)

namespace UI
{

/**
 * @class Button
 * @brief Một lớp UI cơ bản cho nút bấm có thể tương tác.
 *
 * Quản lý các trạng thái hình ảnh (normal, hover, pressed)
 * và xử lý logic "mouse capture" (nhấn-giữ-kéo).
 */
class Button
{
public:

    Button() : normalColor(sf::Color::White), hovered(false), pressed(false), m_isInteractive(true) { }
    /**
     * @brief Hàm khởi tạo.
     * @param textureRef Texture (ảnh) của nút.
     * @param position Vị trí ban đầu (đã căn giữa).
     * @param isInteractive Nút có phản ứng với chuột không (mặc định là có).
     */
    Button(const sf::Texture& textureRef,
           const sf::Vector2f& position,
           bool isInteractive = true); // Thêm giá trị mặc định

    /**
     * @brief Hàm hủy ảo mặc định.
     */
    virtual ~Button() = default;

    /// --- Các hàm Cấu hình (Setters) ---

    /**
     * @brief Đặt vị trí của nút (đã căn giữa).
     */
    void setPosition(const sf::Vector2f& pos);

    /**
     * @brief Đặt tỷ lệ (scale) của nút.
     * Dùng cho các hiệu ứng như ScaleEffect.
     */
    void setScale(float scale);

    /**
     * @brief Gán hàm callback (hàm sẽ được gọi khi click thành công).
     * @param cb Hàm lambda hoặc std::function<void()>.
     */
    void setOnClick(std::function<void()> cb);

    /// --- Các hàm Trạng thái (Getters) ---

    /**
     * @brief Lấy kích thước local bounds (trước khi scale) của sprite.
     */
    sf::FloatRect getLocalBounds() const;

    /**
     * @brief Lấy vị trí hiện tại của nút (điểm origin, thường là tâm).
     */
    sf::Vector2f getPosition() const;

    /**
     * @brief Lấy tham chiếu đến Sprite (để các lớp cha như Slider
     * có thể kiểm tra getGlobalBounds()).
     */
    sf::Sprite& getSprite();

    /// --- Các hàm Vòng lặp chính (Event Loop) ---

    /**
     * @brief Xử lý các sự kiện (Input) - (Nhấn/Thả chuột).
     *
     * QUẢN LÝ TRẠNG THÁI 'pressed'.
     * Triển khai logic "mouse capture":
     * 1. Chỉ đặt 'pressed = true' khi nhấn BÊN TRONG nút.
     * 2. Chỉ gọi 'onClick' khi thả chuột BÊN TRONG nút (nếu 'pressed' là true).
     * 3. 'pressed' được đặt lại là false khi thả chuột (bất kể ở đâu).
     *
     * @return true nếu sự kiện click được hoàn thành, ngược lại false.
     */
    bool handleEvent(const sf::Event& ev, const sf::RenderWindow& window);

    /**
     * @brief Cập nhật trạng thái liên tục (60 lần/giây).
     *
     * QUẢN LÝ TRẠNG THÁI 'hovered'.
     * KHÔNG quản lý 'pressed' (đã bị handleEvent xử lý).
     * Cuối cùng, gọi applyVisualState() để cập nhật màu sắc.
     */
    void update(const sf::RenderWindow& window);

    /**
     * @brief Vẽ nút lên màn hình.
     */
    void draw(sf::RenderTarget& target) const;

    /// --- Hàm Điều khiển (Quan trọng cho Slider) ---

    /**
     * @brief Ép nút vào một trạng thái hình ảnh cụ thể.
     *
     * (HÀM QUAN TRỌNG CHO SLIDER)
     * Cho phép một lớp cha (như Slider) GHI ĐÈ logic tự động
     * (update/handleEvent) của nút này.
     * Cần thiết cho việc kéo-thả (drag-and-drop).
     */
    void setVisualState(bool isHovered, bool isPressed);

/**
     * @brief Kiểm tra xem nút có đang được trỏ chuột VÀ có tương tác không.
     * Dùng để quyết định đổi con trỏ chuột thành hình bàn tay.
     * @return true nếu (hovered == true && m_isInteractive == true).
     */
    bool isHoveredAndInteractive() const;

private:
    /**
     * @brief (Private) Áp dụng màu sắc (phủ màu)
     * dựa trên trạng thái 'pressed' và 'hovered' hiện tại.
     */
    void applyVisualState();

    // --- Biến thành viên ---

    sf::Sprite m_sprite;     // Sprite (hình ảnh) của nút

    // Các màu sắc cho các trạng thái
    sf::Color normalColor;
    sf::Color hoverColor;
    sf::Color pressedColor;

    // Trạng thái logic
    bool m_isInteractive; // Nút có hoạt động không?
    bool hovered;         // Chuột đang trỏ vào? (Quản lý bởi update)
    bool pressed;         // Đang bị nhấn giữ? (Quản lý bởi handleEvent)

    // Hàm callback
    std::function<void()> onClick; // Hàm được gọi khi click
};

} // namespace UI
