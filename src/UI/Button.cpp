#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
#include <cmath>
#include "Button.h"
#include <iostream>

namespace UI
{

/**
 * @brief Hàm khởi tạo (Constructor) của Button.
 * @param textureRef Texture (ảnh) của nút.
 * @param position Vị trí ban đầu.
 * @param isInteractive Nút có phản ứng với chuột không.
 */
Button::Button(const sf::Texture& textureRef,
               const sf::Vector2f& position,
               bool isInteractive):

               // --- DANH SÁCH KHỞI TẠO ---
               // Khởi tạo các trạng thái ban đầu
               hovered(false),
               pressed(false), // Quan trọng: Khởi tạo là false
               m_isInteractive(isInteractive),
               onClick(nullptr)
               {
                   // Gán texture cho sprite
                   m_sprite.setTexture(textureRef);

                   // Thiết lập các màu sắc cho các trạng thái
                   normalColor = sf::Color::White;
                   hoverColor = sf::Color(200, 200, 200);  // Màu nhạt hơn khi di chuột qua
                   pressedColor = sf::Color(150, 150, 150); // Màu đậm hơn khi nhấn giữ

                   // Đặt điểm gốc (origin) của sprite về chính giữa
                   // để việc setPosition và setScale được đồng đều
                   sf::FloatRect spriteSize = m_sprite.getLocalBounds();
                   float centerX = (spriteSize.left + spriteSize.width) / 2.f;
                   float centerY = (spriteSize.top + spriteSize.height) / 2.f;
                   m_sprite.setOrigin(sf::Vector2f(centerX, centerY));

                   // Đặt vị trí ban đầu
                   setPosition(position);
               }


/**
 * @brief Đặt vị trí của nút.
 */
void Button::setPosition(const sf::Vector2f& pos)
{
    m_sprite.setPosition(pos);
}

/**
 * @brief Đặt tỷ lệ (scale) của nút.
 */
void Button::setScale(float scale)
{
    m_sprite.setScale(scale, scale);
}

/**
 * @brief Lấy kích thước local bounds của sprite.
 */
sf::FloatRect Button::getLocalBounds() const
{
    return m_sprite.getLocalBounds();
}

/**
 * @brief Lấy vị trí hiện tại của nút.
 */
sf::Vector2f Button::getPosition() const
{
    return m_sprite.getPosition();
}

/**
 * @brief Xử lý các sự kiện (Input).
 * Đây là nơi quản lý trạng thái "pressed" (đang nhấn).
 */
bool Button::handleEvent(const sf::Event& ev, const sf::RenderWindow& window)
{
    // Nếu nút bị vô hiệu hóa, bỏ qua mọi sự kiện
    if (!m_isInteractive) return false;

    // --- 1. XỬ LÝ NHẤN CHUỘT XUỐNG (Bắt đầu "Mouse Capture") ---
    if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
    {
        // Lấy vị trí chuột tại thời điểm nhấn
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(ev.mouseButton.x, ev.mouseButton.y));

        // Nếu nhấn BÊN TRONG phạm vi của nút
        if (m_sprite.getGlobalBounds().contains(mousePos))
        {
            // "Bắt giữ" trạng thái nhấn
            pressed = true;
            // Cập nhật hình ảnh ngay lập tức
            applyVisualState();

            // Không 'return true' vội, vì "click" chỉ hoàn tất khi thả chuột
        }
    }

    // --- 2. XỬ LÝ THẢ CHUỘT RA (Hoàn tất "Click") ---
    if (ev.type == sf::Event::MouseButtonReleased && ev.mouseButton.button == sf::Mouse::Left)
    {
        // Chỉ xử lý nếu nút đang ở trạng thái "pressed"
        // (nghĩa là cú click bắt đầu từ bên trong nút)
        if (pressed)
        {
            // LUÔN LUÔN thả "bắt giữ" khi thả chuột, bất kể vị trí
            pressed = false;

            // Cập nhật hình ảnh (sẽ quay về 'hover' hoặc 'normal')
            applyVisualState();

            // Lấy vị trí chuột tại thời điểm thả
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(ev.mouseButton.x, ev.mouseButton.y));

            // CHỈ GỌI onClick NẾU:
            // 1. Thả chuột BÊN TRONG phạm vi của nút
            // 2. Đã có hàm callback được gán
            if (m_sprite.getGlobalBounds().contains(mousePos) && onClick != nullptr)
            {
                onClick();
                return true; // Báo cho lớp Game/State biết sự kiện đã được xử lý
            }
        }
    }

    // Nếu không phải là một cú click hoàn chỉnh, trả về false
    return false;
}

/**
 * @brief Cập nhật trạng thái liên tục (60 lần/giây).
 * Đây là nơi quản lý trạng thái "hovered" (di chuột qua).
 */
void Button::update(const sf::RenderWindow& window)
{
    // Nếu nút bị vô hiệu hóa, không làm gì cả
    if (!m_isInteractive) return;

    // Reset 'hovered' mỗi frame
    hovered = false;

    // 'pressed' KHÔNG được reset ở đây.
    // Nó được quản lý hoàn toàn bởi handleEvent.

    // Lấy vị trí chuột hiện tại (dùng polling)
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    // Nếu chuột đang ở bên trong
    if (m_sprite.getGlobalBounds().contains(mousePos))
    {
        hovered = true;
    }

    // Cập nhật hình ảnh dựa trên trạng thái 'hovered' và 'pressed'
    // 'pressed' sẽ là true nếu handleEvent đã "bắt giữ" chuột
    // (ngay cả khi 'hovered' là false - đây chính là logic bạn muốn!)
    applyVisualState();
}

/**
 * @brief Vẽ nút lên màn hình.
 */
void Button::draw(sf::RenderTarget& target) const
{
    target.draw(m_sprite);
}

/**
 * @brief Gán hàm callback (hàm sẽ được gọi khi click thành công).
 */
void Button::setOnClick(std::function<void()> cb)
{
    onClick = cb;
}

/**
 * @brief Lấy đối tượng sprite (dùng cho các lớp cha như Slider).
 */
sf::Sprite& Button::getSprite()
{
    return m_sprite;
}

/**
 * @brief Ép nút vào một trạng thái hình ảnh cụ thể.
 *
 * (HÀM QUAN TRỌNG CHO SLIDER)
 * Hàm này cho phép một lớp cha (như Slider)
 * GHI ĐÈ logic tự động của nút này.
 * Cần thiết cho việc kéo-thả (drag-and-drop).
 */
void Button::setVisualState(bool isHovered, bool isPressed)
{
    if (!m_isInteractive) return;

    // Nhận "mệnh lệnh" từ lớp cha
    hovered = isHovered;
    pressed = isPressed;

    // Áp dụng hình ảnh ngay lập tức
    applyVisualState();
}

bool Button::isHoveredAndInteractive() const
{
    // Trả về true chỉ khi cả hai điều kiện đều thỏa mãn
    return (hovered && m_isInteractive);
}


/**
 * @brief (Private) Áp dụng màu sắc dựa trên trạng thái hiện tại.
 */
void Button::applyVisualState()
{
    if (!m_isInteractive) return;

    // Ưu tiên 1: 'pressed' (Màu đậm)
    if (pressed)
    {
        m_sprite.setColor(pressedColor);
    }
    // Ưu tiên 2: 'hovered' (Màu sáng)
    else if (hovered)
    {
        m_sprite.setColor(hoverColor);
    }
    // Mặc định: 'normal' (Màu bình thường)
    else
    {
        m_sprite.setColor(normalColor);
    }
}

} // namespace UI
