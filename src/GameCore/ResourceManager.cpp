#include "ResourceManager.h" // Phải include file .h tương ứng
#include <iostream>
#include <cassert>

// --- Định nghĩa các hàm ---

ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

void ResourceManager::loadTexture(const std::string& key, const std::string& filePath)
{
    sf::Texture texture;
    if(!texture.loadFromFile(filePath))
    {
        std::cerr << "texture " << key << " cannot load!\n";
        assert(false);
    }

    m_textures[key] = texture;
}

sf::Texture& ResourceManager::getTexture(const std::string& key)
{
    auto it = m_textures.find(key);
    if(it == m_textures.end())
    {
        std::cerr << "texture " << key << " not found!\n";
        assert(false);
    }

    return it -> second;
}

void ResourceManager::loadFont(const std::string& key, const std::string& filePath)
{
    sf::Font font;
    if(!font.loadFromFile(filePath))
    {
        std::cerr << "font " << key << " cannot load!\n";
        assert(false);
    }

    m_fonts[key] = font;
}

sf::Font& ResourceManager::getFont(const std::string& key)
{
    auto it = m_fonts.find(key);
    if(it == m_fonts.end())
    {
        std::cerr << "font " << key << " not found!\n";
        assert(false);
    }
    return it -> second;
}

void ResourceManager::loadSoundBuffer(const std::string& key, const std::string& filePath)
{
    sf::SoundBuffer buffer;
    if(!buffer.loadFromFile(filePath))
    {
        std::cerr << "buffer " << key << " cannot load!\n";
        assert(false);
    }

    m_soundBuffers[key] = buffer;
}

sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& key)
{
    auto it = m_soundBuffers.find(key);
    if(it == m_soundBuffers.end())
    {
        std::cerr << "buffer " << key << " not found!\n";
        assert(false);
    }

    return it -> second;
}

void ResourceManager::loadCursor(const std::string& key, sf::Cursor::Type type)
{
    auto cursor = std::make_unique<sf::Cursor>();

    if (cursor->loadFromSystem(type))
    {
        // Nếu load thành công, chuyển quyền sở hữu vào Map
        m_cursors[key] = std::move(cursor);
    }
    else
    {
        std::cerr << "Failed to load system cursor type: " << type << "\n";
        // Không assert false ở đây, vì nếu lỗi hệ thống thì dùng cursor mặc định cũng được
    }
}

sf::Cursor& ResourceManager::getCursor(const std::string& key)
{
    auto it = m_cursors.find(key);
    if (it == m_cursors.end())
    {
        std::cerr << "Cursor key not found: " << key << "!\n";
        assert(false);
    }
    return *(it->second); // Trả về tham chiếu tới object thật
}

void ResourceManager::playMusic(int themeIndex) {
    // Nếu đang phát đúng bài này rồi thì thôi, không load lại
    if (m_currentMusicTheme == themeIndex && m_backgroundMusic.getStatus() == sf::SoundSource::Playing) {
        return;
    }

    std::string filename;
    if (themeIndex == 0) filename = "resources/sounds/music_relax.ogg"; // Theme 1
    else if (themeIndex == 1) filename = "resources/sounds/music_epic.ogg";  // Theme 2
    else filename = "resources/sounds/music_classic.ogg"; // Theme 3 (Fallback)

    // sf::Music dùng openFromFile (stream) chứ không load buffer
    if (m_backgroundMusic.openFromFile(filename)) {
        m_backgroundMusic.setLoop(true);
        m_backgroundMusic.play();
        m_currentMusicTheme = themeIndex;

        // Cập nhật volume ngay khi play
        // (Giả sử GlobalSetting đã được include hoặc truyền vào)
        // Tốt nhất là gọi setMusicVolume sau khi play ở nơi gọi hàm này
    } else {
        std::cout << "[ERROR] Cannot load music: " << filename << std::endl;
    }
}

void ResourceManager::setMusicVolume(float volume) {
    m_backgroundMusic.setVolume(volume);
}

void ResourceManager::stopMusic() {
    m_backgroundMusic.stop();
}

ResourceManager::ResourceManager() { };
