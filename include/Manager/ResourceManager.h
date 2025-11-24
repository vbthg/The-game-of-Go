#pragma once
#include <map>
#include <string>
#include <memory> // Cho std::unique_ptr
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window/Cursor.hpp> // <-- THÊM VÀO

class ResourceManager {
public:
    // --- Quản lý Singleton ---
    static ResourceManager& getInstance();

    ResourceManager(ResourceManager const&) = delete;
    void operator=(ResourceManager const&) = delete;

    // --- Khai báo các hàm tài nguyên ---

    /**
     * @brief Tải một texture từ file và lưu trữ bằng một key.
     */
    void loadTexture(const std::string& key, const std::string& filePath);

    /**
     * @brief Lấy một texture đã được tải bằng key.
     */
    sf::Texture& getTexture(const std::string& key);

    /**
     * @brief Tải một font từ file.
     */
    void loadFont(const std::string& key, const std::string& filePath);

    /**
     * @brief Lấy một font đã được tải.
     */
    sf::Font& getFont(const std::string& key);

    /**
     * @brief Tải một sound buffer từ file.
     */
    void loadSoundBuffer(const std::string& key, const std::string& filePath);

    /**
     * @brief Lấy một sound buffer đã được tải.
     */
    sf::SoundBuffer& getSoundBuffer(const std::string& key);

    void loadCursor(const std::string& key, sf::Cursor::Type type);
    sf::Cursor& getCursor(const std::string& key);

    // [MỚI] Hàm quản lý nhạc nền
    void playMusic(int themeIndex); // 0: Relax, 1: Epic...
    void setMusicVolume(float volume); // 0 - 100
    void stopMusic();

private:
    /**
     * @brief Hàm khởi tạo (Constructor) là PRIVATE.
     */
    ResourceManager(); // Chỉ khai báo

    // Các map để lưu trữ tài nguyên
    std::map<std::string, sf::Texture> m_textures;
    std::map<std::string, sf::Font> m_fonts;
    std::map<std::string, sf::SoundBuffer> m_soundBuffers;
    std::map<std::string, std::unique_ptr<sf::Cursor>> m_cursors;

    sf::Music m_backgroundMusic;
    int m_currentMusicTheme = -1;
};

