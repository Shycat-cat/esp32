#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- 加载密钥（secrets.h 已 gitignore）----------
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets.example.h"
#endif

namespace Config {
    constexpr unsigned long BAUD_RATE = 115200;
    constexpr unsigned long TASK_INTERVAL_MS = 50;

    // WiFi 配置（值来自 secrets.h）
    constexpr const char* WIFI_SSID = ::WIFI_SSID;
    constexpr const char* WIFI_PASSWORD = ::WIFI_PASSWORD;
    constexpr const int WIFI_TIMEOUT_MS = 10000;

    // MQTT 配置（值来自 secrets.h）
    constexpr const char* MQTT_SERVER = ::MQTT_SERVER;
    constexpr const int MQTT_PORT = ::MQTT_PORT;
    constexpr const char* MQTT_USER = ::MQTT_USER;
    constexpr const char* MQTT_PASSWORD = ::MQTT_PASSWORD;
    constexpr const char* MQTT_CLIENT_ID = ::MQTT_CLIENT_ID;
    constexpr const char* MQTT_TOPIC_COMMAND = "door/command/open";
    constexpr const int MQTT_TIMEOUT_MS = 10000;

    // 引脚配置
    namespace Pins {
        constexpr int SERVO_PIN = 13;

        constexpr int RFID_SDA = 21;
        constexpr int RFID_SCL = 22;

        constexpr int OLED_SDA = 16;
        constexpr int OLED_SCL = 17;
    }

    // 舵机配置
    namespace Servo {
        constexpr int MIN_PULSE_WIDTH = 500;
        constexpr int MAX_PULSE_WIDTH = 2500;
        constexpr int OPEN_ANGLE = 60;
        constexpr int CLOSE_ANGLE = 0;
        constexpr int HOLD_TIME_MS = 1000;
    }

    // RFID 配置
    namespace Rfid {
        constexpr uint8_t I2C_ADDRESS = 0x28;
        constexpr int RST_PIN = -1;
    }

    // OLED 配置
    namespace Oled {
        constexpr int SCREEN_WIDTH = 128;
        constexpr int SCREEN_HEIGHT = 64;
        constexpr int OLED_RESET = -1;
        constexpr int I2C_ADDRESS = 0x3C;
    }
}

#endif
