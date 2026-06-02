#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <string>

class DisplayManager {
public:
    /// @brief 初始化 OLED 显示屏（I2C）
    /// @param sda    I2C SDA 引脚
    /// @param scl    I2C SCL 引脚
    /// @param width  屏幕宽度（默认 128）
    /// @param height 屏幕高度（默认 64）
    /// @param reset  复位引脚（-1 为无）
    /// @param i2cAddr I2C 地址（默认 0x3C）
    /// @return true 初始化成功
    bool begin(int sda, int scl,
               int width = 128, int height = 64,
               int reset = -1, uint8_t i2cAddr = 0x3C);

    /// @brief 在屏幕上显示单行消息（居中）
    void showMessage(const std::string& line1);
    void showMessage(const std::string& line1, const std::string& line2);

    /// @brief 显示卡片 UID（大字居中）
    void showCardUID(const std::string& uid);

    /// @brief 清屏
    void clear();

private:
    TwoWire* _i2c = nullptr;
    Adafruit_SSD1306* _display = nullptr;
    int _width = 128;
    int _height = 64;
};

#endif
