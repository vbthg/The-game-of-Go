#pragma once
#include <string>
#include <vector>

class GlobalSetting {
public:
    // Singleton Access
    static GlobalSetting& getInstance();

    // --- DỮ LIỆU CẤU HÌNH ---
    float musicVolume; // 0.0 - 100.0
    float sfxVolume;   // 0.0 - 100.0

    int stoneThemeIndex;
    int boardThemeIndex;
    int musicThemeIndex;

    int timeLimitIndex;
    int komiIndex;

    // --- CÁC HÀM TIỆN ÍCH ---
    int getTimeLimitInSeconds() const;
    float getKomiValue() const;
    std::string getBoardTextureKey(int size) const;
    std::string getStoneTextureKey(bool isBlack, int size) const;

    void saveToFile(const std::string& filename = "assets/setting.txt");
    void loadFromFile(const std::string& filename = "assets/setting.txt");

private:
    // Private Constructor
    GlobalSetting();

    // Cấm copy
    GlobalSetting(const GlobalSetting&) = delete;
    void operator=(const GlobalSetting&) = delete;
};
