#include "About.h"
#include <iostream>

// Giả định kích thước cửa sổ nếu cần tính toán tương đối,
// nhưng tốt nhất là dùng m_window.getSize()
const float PANEL_WIDTH = 600.f;
const float PANEL_HEIGHT = 500.f;
const float SCROLLBAR_WIDTH = 20.f;

About::About(sf::RenderWindow& window)
    : m_window(window)
    , m_requestedState(GameStateType::NoChange) // Mặc định giữ nguyên trạng thái hiện tại
    , m_scrollOffset(0.f)
    , m_maxScroll(0.f)
    , m_viewHeight(0.f)
    , m_backBtn(ResourceManager::getInstance().getTexture("about_back_btn"), {62.f, 57.f}, true) // Back button position restored
{
    createUI();
}

void About::createUI() {
    sf::Vector2u windowSize = m_window.getSize();

    // 1. Setup Nền mờ (Background)
    // Nếu có ảnh nền: m_background.setTexture(ResourceManager::getInstance().getTexture("bg_menu"));
    // Ở đây tôi dùng màu tối để làm mờ màn hình phía sau nếu không có ảnh
    m_background.setColor(sf::Color(0, 0, 0, 150)); // Đen mờ

    // 2. Setup Panel (Cửa sổ ở giữa)
    m_panel.setSize(sf::Vector2f(PANEL_WIDTH, PANEL_HEIGHT));
    m_panel.setFillColor(sf::Color(50, 50, 50, 230)); // Màu xám đậm
    m_panel.setOutlineColor(sf::Color::White);
    m_panel.setOutlineThickness(2.f);
    m_panel.setOrigin(PANEL_WIDTH / 2, PANEL_HEIGHT / 2);
    m_panel.setPosition(windowSize.x / 2.f, windowSize.y / 2.f);

    // Lấy Font từ ResourceManager (Singleton)
    sf::Font& font = ResourceManager::getInstance().getFont("main_font"); // Key font giả định

    // 3. Setup Title
    m_titleText.setFont(font);
    m_titleText.setString("ABOUT PROJECT");
    m_titleText.setCharacterSize(32);
    m_titleText.setFillColor(sf::Color::White);
    // Căn giữa title phía trên panel
    sf::FloatRect titleBounds = m_titleText.getLocalBounds();
    m_titleText.setOrigin(titleBounds.width / 2, 0);
    m_titleText.setPosition(windowSize.x / 2.f, (windowSize.y / 2.f) - (PANEL_HEIGHT / 2) + 20.f);

    // 4. Setup Content Text (Nội dung từ PDF đồ án)
    m_contentText.setFont(font);
    m_contentText.setCharacterSize(20);
    m_contentText.setFillColor(sf::Color(220, 220, 220));

    std::string content =
        "UNIVERSITY OF SCIENCE - VNUHCM\n"
        "DEPARTMENT OF SOFTWARE ENGINEERING\n\n"
        "SUBJECT: INTRODUCTION TO COMPUTER SCIENCE\n"
        "PROJECT: GO GAME (CO VAY)\n\n"
        "--- TEAM MEMBERS ---\n"
        "1. [Vo Ba Thong] - [25125036]\n\n"
        "--- FEATURES ---\n"
        "- 2 Player Mode\n"
        "- Player vs AI (Minimax Alpha-Beta)\n"
        "- Undo/Redo & Save/Load Game\n\n"
        "Copyright 2025. All rights reserved.\n"
        "\n\nThank you for playing!\n\n";

    // Lưu ý: Cần xử lý wstring nếu dùng Tiếng Việt có dấu, ở đây tôi dùng string thường cho đơn giản
    // Hoặc setString(sf::String::fromUtf8(content.begin(), content.end()));
    m_contentText.setString(content);

    // Định vị text (trong không gian ảo của View)
    m_contentText.setPosition(0, 0);

    // 5. Setup Scroll View (Camera cắt chữ)
    // Vùng nhìn thấy được (trừ đi header và footer của panel)
    float headerHeight = 80.f;
    float footerHeight = 60.f;
    m_viewHeight = PANEL_HEIGHT - headerHeight - footerHeight;
    float contentWidth = PANEL_WIDTH - 40.f - SCROLLBAR_WIDTH; // Trừ padding và scrollbar

    // Setup View
    m_scrollView.setSize(contentWidth, m_viewHeight);
    m_scrollView.setCenter(contentWidth / 2.f, m_viewHeight / 2.f); // Center ban đầu

    // Tính toán Viewport (Vị trí view trên màn hình thực tế)
    // Cần quy đổi từ pixel sang tỉ lệ 0.0 - 1.0 so với cửa sổ
    float viewportX = (windowSize.x - contentWidth) / 2.f / windowSize.x;
    // Canh chỉnh vị trí Y hơi khó một chút, cần tính toán kỹ dựa trên vị trí Panel
    float panelTopY = (windowSize.y - PANEL_HEIGHT) / 2.f;
    float viewportY = (panelTopY + headerHeight) / windowSize.y;
    float viewportW = contentWidth / windowSize.x;
    float viewportH = m_viewHeight / windowSize.y;

    m_scrollView.setViewport(sf::FloatRect(viewportX, viewportY, viewportW, viewportH));

    // Tính toán giới hạn cuộn
    float totalTextHeight = m_contentText.getGlobalBounds().height;
    if (totalTextHeight > m_viewHeight) {
        m_maxScroll = totalTextHeight - m_viewHeight;
    } else {
        m_maxScroll = 0;
    }

    // 6. Setup Scrollbar
    // Giả định class Slider(x, y, width, height)
    float sliderX = (windowSize.x / 2.f) + (PANEL_WIDTH / 2.f) - SCROLLBAR_WIDTH - 10.f;
    float sliderY = panelTopY + headerHeight;

//    m_scrollbar = std::make_unique<UI::Slider>(sliderX, sliderY, SCROLLBAR_WIDTH, m_viewHeight);

    // BƯỚC 1: Lấy Texture cho thanh trượt
    // Class Slider yêu cầu tham chiếu Texture (const sf::Texture&).
    // Texture này PHẢI tồn tại trong suốt thời gian sống của Slider.
    // Hãy đảm bảo bạn đã load ảnh này trong ResourceManager, hoặc dùng tạm texture của nút nếu chưa có.
    sf::Texture& sliderTrackTex = ResourceManager::getInstance().getTexture("about_slider_track");
    // LƯU Ý: Nếu chưa có ảnh "slider_track", hãy đổi tạm thành key của một ảnh khác (ví dụ "button") để test code.

    // BƯỚC 2: Khởi tạo Slider với đúng tham số mới
    // Slider(Orientation, Texture, x, y, length)
    m_scrollbar = std::make_unique<UI::Slider>(
        UI::Orientation::Vertical,  // Hướng dọc
        sliderTrackTex,             // Texture nền
        510.f, 450.f,           // Vị trí
        m_viewHeight                // Chiều dài
    );

    // BƯỚC 3: Cài đặt Callback (Dùng setOnValueChange thay vì setCallback)
    m_scrollbar->setOnValueChange([this](float percent) {
        this->updateScroll(percent);
    });

    // 7. Setup Back Button
    // 1. Load Sprite (Texture) từ ResourceManager
    // Đảm bảo bạn có ảnh tên "btn_back" hoặc thay bằng tên key đúng của bạn
//    sf::Texture& backTex = ResourceManager::getInstance().getTexture("about_back_btn");

    // 2. Gán Texture cho Button
    // True ở tham số thứ 2 để tự động reset kích thước rect theo ảnh
//    m_backBtn.getSprite().setTexture(backTex);

    // Căn giữa nút Back ở cạnh dưới Panel
    sf::FloatRect btnSize = m_backBtn.getSprite().getLocalBounds();
    m_backBtn.getSprite().setOrigin(btnSize.width / 2.f, btnSize.height / 2.f);

    // Đặt vị trí (cách mép dưới panel một chút)
    float btnY = (windowSize.y / 2.f) + (PANEL_HEIGHT / 2.f) - 50.f;
    m_backBtn.setPosition(sf::Vector2f(62.f, 57.f));

    // 3. Gán sự kiện click (onBackButtonClick)
    m_backBtn.setOnClick([this]() {
        this->onBackClick();
    });
}

void About::onBackClick() {
    // Chuyển trạng thái về MENU
    std::cout << "back button clicked!\n";
    m_requestedState = GameStateType::MainMenu;
}

void About::updateScroll(float percent) {
    // percent chạy từ 0.0 đến 1.0
    if (m_maxScroll <= 0) return;

    // Tính toán vị trí Y mới của View
    // Khi cuộn xuống, thực chất là view đi xuống (tăng Y center)
    float currentScrollY = m_maxScroll * percent;

    // Center mặc định là m_viewHeight / 2.
    // Khi cuộn, ta cộng thêm offset.
    float newCenterY = (m_viewHeight / 2.f) + currentScrollY;

    sf::Vector2f center = m_scrollView.getCenter();
    center.y = newCenterY;
    m_scrollView.setCenter(center);
}

void About::handleEvent(sf::Event& event) {
    // 1. Xử lý nút Back
    m_backBtn.handleEvent(event, m_window);

    // 2. Xử lý thanh cuộn
    if (m_scrollbar) {
        m_scrollbar->handleEvent(event, m_window);
    }
}

GameStateType About::update(float deltaTime) {
    // Cập nhật hiệu ứng nút bấm (hover, click animation...)
    m_backBtn.update(m_window);

    if (m_scrollbar) {
        m_scrollbar->update(m_window); // Để slider xử lý việc kéo thả chuột
    }

    // Trả về trạng thái được yêu cầu (mặc định là NoChange, nếu bấm Back sẽ là MENU)

    return m_requestedState;
}

void About::draw() {
    // 1. Vẽ nền tối
    m_window.draw(m_background);

    // 2. Vẽ khung panel
    m_window.draw(m_panel);
    m_window.draw(m_titleText);

    // 3. Vẽ nội dung (Text) với View cắt
    // Lưu lại view mặc định của window
    sf::View defaultView = m_window.getView();

    // Áp dụng view cuộn
    m_window.setView(m_scrollView);

    // Vẽ text (Text nằm trong toạ độ local của View)
    m_window.draw(m_contentText);

    // Khôi phục view mặc định để vẽ các thành phần UI khác (scrollbar, button)
    m_window.setView(defaultView);

    // 4. Vẽ thanh cuộn và nút
    if (m_scrollbar) {
        m_scrollbar->draw(m_window);
    }
    m_backBtn.draw(m_window);
}
