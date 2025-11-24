#include "Timeline.h"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>

namespace UI
{
const float PI = std::acos(-1.f);

Timeline::Timeline(sf::Vector2f position, sf::Vector2f size,
                   const sf::Texture& bgTex, const sf::Texture& tooltipBgTex, const sf::Font& font)
    : m_position(position)
    , m_size(size)
    , m_font(font)
    , m_isTooltipVisible(false)
{
    // Setup Background
    m_background.setTexture(bgTex);
    sf::FloatRect bounds = m_background.getLocalBounds();
    m_background.setOrigin(bounds.width / 2.f, bounds.height / 2.f); // Tâm ở giữa
    m_background.setPosition(m_position);

    // Scale background cho khớp size (nếu texture không khớp)
//    sf::Vector2u texSize = bgTex.getSize();
//    if (texSize.x > 0 && texSize.y > 0) {
//        m_background.setScale(m_size.x / (float)texSize.x, m_size.y / (float)texSize.y);
//    }

    // Setup Tooltip
    m_tooltipBackground.setTexture(tooltipBgTex);
    m_tooltipText.setFont(m_font);
    m_tooltipText.setCharacterSize(14);
    m_tooltipText.setFillColor(sf::Color::White);
}

void Timeline::handleEvent(sf::Event& event, const sf::RenderWindow& window)
{
    // Timeline chủ yếu là visual, logic chuột xử lý trong update
    // Có thể thêm click event ở đây nếu muốn tính năng click vào timeline để nhảy đến nước đi
    (void)event;
    (void)window;
}

void Timeline::draw(sf::RenderTarget& target) const
{
    // 1. Vẽ khung nền timeline
    target.draw(m_background);

    // 2. Vẽ các đoạn (Segments)
    for (const auto& seg : m_segments)
    {
        target.draw(seg.shape);
    }

    // 3. Vẽ Tooltip (nếu đang hover) - Vẽ cuối cùng để đè lên trên
    if (m_isTooltipVisible)
    {
        target.draw(m_tooltipBackground);
        target.draw(m_tooltipText);
    }
}

void Timeline::update(float deltaTime, const sf::RenderWindow& window)
{
    // Bắt đầu vẽ từ mép trái
    float currentX = m_position.x - m_size.x / 2.f;
    bool needsRecalculate = false;
    bool foundHover = false;

    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    for (auto it = m_segments.begin(); it != m_segments.end(); )
    {
        auto& seg = *it;

        // --- 1. XỬ LÝ HIỆU ỨNG ANIMATION ---
        if (seg.state != TimelineSegment::State::STATIC)
        {
            seg.animTimer = std::min(seg.animTimer + deltaTime, seg.animDuration);
            float ratio = (seg.animDuration > 0) ? seg.animTimer / seg.animDuration : 1.f;

            // Easing function (Sine Ease Out) cho mượt
            float easedRatio = std::sin(ratio * (PI / 2.f));

            // Lerp (Linear Interpolation) độ rộng
            float currentWidth = seg.startWidth + (seg.targetWidth - seg.startWidth) * easedRatio;
            seg.shape.setSize({currentWidth, m_size.y});

            if (ratio >= 1.f)
            {
                if (seg.state == TimelineSegment::State::SHRINKING_OUT)
                {
                    // Cất vào kho (Overflow) và xóa khỏi danh sách hiển thị
                    TimelineSegment storedSeg = seg;
                    storedSeg.state = TimelineSegment::State::STATIC; // Reset state
                    m_overflowSegments.push_back(storedSeg);

                    it = m_segments.erase(it);
                    needsRecalculate = true;
                    continue; // Đã xóa phần tử, không tăng it
                }

                // SLIDING_IN hoàn tất -> Chuyển sang STATIC
                needsRecalculate = true;
                seg.state = TimelineSegment::State::STATIC;
                seg.shape.setSize({seg.targetWidth, m_size.y});
            }
        }

        // --- 2. CẬP NHẬT VỊ TRÍ ---
        float currentY = m_position.y - m_size.y / 2.f;
        seg.shape.setPosition(currentX, currentY);

        // --- 3. XỬ LÝ TOOLTIP (HOVER) ---
        // Chỉ kiểm tra hover nếu chưa tìm thấy thằng nào hover trước đó (để tránh chồng chéo)
        if (!foundHover && seg.shape.getGlobalBounds().contains(mousePos))
        {
             foundHover = true;
             m_isTooltipVisible = true;

             // Tạo nội dung text
             std::stringstream ss;
             ss << (seg.isBlack ? "Black" : "White") << " (" << seg.moveCoords << ")\n"
                << std::fixed << std::setprecision(1) << seg.actualTime << "s";
             m_tooltipText.setString(ss.str());

             // Căn chỉnh background của tooltip theo text
             sf::FloatRect textBounds = m_tooltipText.getLocalBounds();
             sf::Vector2u tipBgSize = m_tooltipBackground.getTexture()->getSize();

             // Padding cho đẹp
             float padding = 10.f;
             float tipWidth = textBounds.width + padding * 2;
             float tipHeight = textBounds.height + padding * 2;

             if (tipBgSize.x > 0) {
                 m_tooltipBackground.setScale(tipWidth / tipBgSize.x, tipHeight / tipBgSize.y);
             }

             // Đặt vị trí tooltip (trên đầu chuột một chút)
             m_tooltipBackground.setPosition(mousePos.x + 10.f, mousePos.y - tipHeight - 10.f);

             // Đặt text vào giữa background tooltip
             sf::Vector2f bgPos = m_tooltipBackground.getPosition();
             m_tooltipText.setPosition(bgPos.x + padding, bgPos.y + padding);
        }

        // Cộng dồn X để vẽ đoạn tiếp theo
        currentX += seg.shape.getSize().x;
        ++it;
    }

    if (!foundHover) m_isTooltipVisible = false;
    if (needsRecalculate) recalculateProportions();
}

void Timeline::addMove(float time, bool isBlack, const std::string& coords, bool animate)
{
    if (time <= 0.f) time = 0.1f;

    // Xử lý tràn (Overflow)
    if (m_segments.size() >= static_cast<size_t>(m_maxMoves))
    {
        auto& oldSegment = m_segments.front();

        if (animate) {
            // Chơi thường: Animation thu nhỏ (SHRINKING_OUT)
            if (oldSegment.state == TimelineSegment::State::STATIC) {
                oldSegment.state = TimelineSegment::State::SHRINKING_OUT;
                oldSegment.animTimer = 0.f;
                oldSegment.startWidth = oldSegment.shape.getSize().x;
                oldSegment.targetWidth = 0.f;
            }
        } else {
            // Redo (Spam): Cất vào kho ngay lập tức (tránh giật lag)
            m_overflowSegments.push_back(oldSegment);
            m_segments.pop_front();
        }
    }

    TimelineSegment newSegment;
    newSegment.actualTime = time;
    newSegment.isBlack = isBlack;
    newSegment.moveCoords = coords;

    // Setup màu sắc
    newSegment.shape.setFillColor(isBlack ? m_blackColor : m_whiteColor);
    newSegment.shape.setOutlineThickness(-1.f); // Viền trong
    newSegment.shape.setOutlineColor(sf::Color(100, 100, 100));

    if (animate) {
        newSegment.state = TimelineSegment::State::SLIDING_IN;
        newSegment.animTimer = 0.f;
        newSegment.startWidth = 0.f;
        newSegment.targetWidth = m_slideInWidth; // Độ rộng ban đầu khi slide vào
        newSegment.shape.setSize({0.f, m_size.y});
    } else {
        // Redo: Hiện ngay lập tức
        newSegment.state = TimelineSegment::State::STATIC;
        // Size sẽ được tính lại ngay bên dưới
    }

    m_segments.push_back(newSegment);
    recalculateProportions();
}

void Timeline::removeLastSegment()
{
    if (m_segments.empty()) return;

    m_segments.pop_back(); // Xóa nước đi mới nhất (bên phải)

    // Lấy lại nước đi cũ từ kho (bên trái) nếu có
    if (!m_overflowSegments.empty())
    {
        TimelineSegment recoveredSeg = m_overflowSegments.back();
        m_overflowSegments.pop_back();

        // Undo là tức thì -> Không Animation
        recoveredSeg.state = TimelineSegment::State::STATIC;

        m_segments.push_front(recoveredSeg); // Chèn lại vào đầu
    }

    recalculateProportions(); // Tính lại bố cục ngay lập tức
}

float Timeline::getLastMoveTime() const
{
    if (m_segments.empty()) return 0.f;
    return m_segments.back().actualTime;
}

void Timeline::clear() {
    m_segments.clear();
    m_overflowSegments.clear();
}

void Timeline::recalculateProportions() {
    float totalStaticTime = 0.f;
    float totalAnimatedWidth = 0.f;

    // Bước 1: Tính tổng thời gian và tổng không gian bị chiếm bởi animation
    for (const auto& seg : m_segments) {
        if (seg.state == TimelineSegment::State::STATIC) {
            totalStaticTime += seg.actualTime;
        }
        else {
            // Các thanh đang animation (Slide In/Shrink Out) chiếm một độ rộng cố định
            totalAnimatedWidth += seg.targetWidth;
        }
    }

    // Bước 2: Tính không gian còn lại cho các thanh Static
    float availableStaticWidth = m_size.x - totalAnimatedWidth;
    if (availableStaticWidth < 0) availableStaticWidth = 0;

    if (totalStaticTime <= 0.f) return;

    // Bước 3: Chia lại độ rộng cho các thanh Static dựa trên tỉ lệ thời gian
    for (auto& seg : m_segments) {
        if (seg.state == TimelineSegment::State::STATIC) {
            float ratio = seg.actualTime / totalStaticTime;
            float newWidth = ratio * availableStaticWidth;

            seg.shape.setSize({newWidth, m_size.y});

            // Cập nhật tham số width để dùng nếu sau này nó bị Shrink Out
            seg.startWidth = newWidth;
            seg.targetWidth = newWidth;
        }
    }
}

} // namespace UI
