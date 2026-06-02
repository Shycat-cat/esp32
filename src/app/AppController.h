#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include <WiFi.h>
#include <vector>
#include <string>
#include <functional>

#include "drivers/RfidManager.h"
#include "drivers/MqttManager.h"
#include "drivers/ServoManager.h"
#include "drivers/DisplayManager.h"
#include "drivers/WifiManager.h"

enum class AppState {
    INITIALIZING,
    WIFI_CONNECTING,
    MQTT_CONNECTING,
    IDLE,
    CARD_READING,
    DOOR_OPENING,
    ERROR
};

class AppController {
public:
    static AppController& getInstance();

    void begin();
    void update();

    void onCardDetected(const std::string& uid);
    void onMqttMessage(const std::string& topic, const std::string& payload);
    void onDoorOpened();

private:
    AppController() = default;
    AppController(const AppController&) = delete;
    AppController& operator=(const AppController&) = delete;

    void transitionTo(AppState newState);
    void handleIdle();
    bool isCardAuthorized(const std::string& uid);
    void connectWiFi();
    void connectMQTT();

    AppState _state = AppState::INITIALIZING;
    std::vector<std::string> _authorizedCards;

    // 驱动实例
    WifiManager    _wifi;
    DisplayManager _display;
    ServoManager   _servo{Config::Pins::SERVO_PIN,
                          Config::Servo::MIN_PULSE_WIDTH,
                          Config::Servo::MAX_PULSE_WIDTH};
    RfidManager    _rfid;
    MqttManager    _mqtt;

    unsigned long _wifiConnectStartTime = 0;
    unsigned long _mqttConnectStartTime = 0;
};

#endif
