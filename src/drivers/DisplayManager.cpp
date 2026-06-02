#include "DisplayManager.h"

bool DisplayManager::begin(int sda, int scl, int width, int height, int reset, uint8_t i2cAddr) {
    _width = width;
    _height = height;

    _i2c = new TwoWire(1);
    _i2c->begin(sda, scl);

    _display = new Adafruit_SSD1306(width, height, _i2c, reset);

    if (!_display->begin(SSD1306_SWITCHCAPVCC, i2cAddr)) {
        Serial.println("SSD1306 allocation failed!");
        return false;
    }

    _display->clearDisplay();
    _display->setTextSize(1);
    _display->setTextColor(SSD1306_WHITE);
    _display->display();

    Serial.println("OLED display initialized.");
    return true;
}

void DisplayManager::showMessage(const std::string& line1) {
    if (!_display) return;
    _display->clearDisplay();
    _display->setTextSize(1);
    _display->setCursor(0, 20);
    _display->println(line1.c_str());
    _display->display();
}

void DisplayManager::showMessage(const std::string& line1, const std::string& line2) {
    if (!_display) return;
    _display->clearDisplay();
    _display->setTextSize(1);
    _display->setCursor(0, 16);
    _display->println(line1.c_str());
    _display->setCursor(0, 36);
    _display->println(line2.c_str());
    _display->display();
}

void DisplayManager::showCardUID(const std::string& uid) {
    if (!_display) return;
    _display->clearDisplay();
    _display->setTextSize(1);
    _display->setCursor(0, 16);
    _display->println("Card UID:");
    _display->setTextSize(2);
    _display->setCursor(0, 36);
    _display->println(uid.c_str());
    _display->display();
}

void DisplayManager::clear() {
    if (_display) {
        _display->clearDisplay();
        _display->display();
    }
}
