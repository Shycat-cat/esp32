#include "AppController.h"
#include "config.h"

// 静态单例
AppController& AppController::getInstance() {
    static AppController instance;
    return instance;
}

void AppController::begin() {
    Serial.begin(Config::BAUD_RATE);
    delay(100);

    Serial.println("\n\n=== Smart Door Lock Starting ===");

    // 初始化 OLED 显示屏
    if (!_display.begin(Config::Pins::OLED_SDA, Config::Pins::OLED_SCL,
                        Config::Oled::SCREEN_WIDTH, Config::Oled::SCREEN_HEIGHT,
                        Config::Oled::OLED_RESET, Config::Oled::I2C_ADDRESS)) {
        Serial.println("OLED init failed!");
    }
    _display.showMessage("System Starting...");

    // 初始化舵机
    _servo.begin();

    // 初始化 RFID 读卡器
    _rfid.begin(Config::Pins::RFID_SDA, Config::Pins::RFID_SCL,
                Config::Rfid::I2C_ADDRESS, Config::Rfid::RST_PIN);

    // 初始化 MQTT 客户端
    _mqtt.begin(Config::MQTT_SERVER, Config::MQTT_PORT);
    _mqtt.setCallback([this](const std::string& topic, const std::string& payload) {
        onMqttMessage(topic, payload);
    });

    // 加载授权卡列表（生产环境应从 EEPROM/NVS 读取）
    _authorizedCards.push_back("DE AD BE EF");
    _authorizedCards.push_back("12 34 56 78");

    // 开始连接 WiFi
    transitionTo(AppState::WIFI_CONNECTING);
    connectWiFi();
}

void AppController::update() {
    // 更新各模块（非阻塞）
    _servo.update();
    _mqtt.update();

    // 处理 WiFi 连接状态
    if (_state == AppState::WIFI_CONNECTING) {
        if (_wifi.isConnected()) {
            Serial.println(("WiFi connected, IP: " + _wifi.getLocalIP()).c_str());
            _display.showMessage("WiFi Connected", _wifi.getLocalIP());
            transitionTo(AppState::MQTT_CONNECTING);
            connectMQTT();
        } else if (millis() - _wifiConnectStartTime > Config::WIFI_TIMEOUT_MS) {
            Serial.println("WiFi connection timeout!");
            _display.showMessage("WiFi Timeout!");
            transitionTo(AppState::ERROR);
        }
        return;
    }

    // 处理 MQTT 连接状态
    if (_state == AppState::MQTT_CONNECTING) {
        if (_mqtt.isConnected()) {
            Serial.println("MQTT connected");
            _display.showMessage("System Ready");
            transitionTo(AppState::IDLE);
        } else if (millis() - _mqttConnectStartTime > Config::MQTT_TIMEOUT_MS) {
            Serial.println("MQTT connection timeout!");
            _display.showMessage("MQTT Timeout!");
            transitionTo(AppState::ERROR);
        }
        return;
    }

    // 空闲状态，检测 RFID 刷卡
    if (_state == AppState::IDLE) {
        handleIdle();
    }
}

void AppController::connectWiFi() {
    _wifi.begin(Config::WIFI_SSID, Config::WIFI_PASSWORD);
    _wifiConnectStartTime = millis();
}

void AppController::connectMQTT() {
    Serial.print("Connecting to MQTT broker: ");
    Serial.println(Config::MQTT_SERVER);

    _mqtt.connect(Config::MQTT_CLIENT_ID, Config::MQTT_USER, Config::MQTT_PASSWORD);
    _mqtt.subscribe(Config::MQTT_TOPIC_COMMAND);
    _mqttConnectStartTime = millis();
}

void AppController::handleIdle() {
    if (_rfid.isCardPresent()) {
        std::string uid = _rfid.readUID();
        if (!uid.empty()) {
            onCardDetected(uid);
        }
    }
}

void AppController::onCardDetected(const std::string& uid) {
    Serial.print("Card detected: ");
    Serial.println(uid.c_str());

    _display.showCardUID(uid);

    if (isCardAuthorized(uid)) {
        Serial.println("Access Granted");
        _display.showMessage("Access Granted");
        transitionTo(AppState::DOOR_OPENING);

        _servo.openAsync(Config::Servo::OPEN_ANGLE,
            [this]() { onDoorOpened(); });
    } else {
        Serial.println("Access Denied");
        _display.showMessage("Access Denied");
        // TODO: 记录未授权尝试 → MQTT 上报
    }
}

void AppController::onMqttMessage(const std::string& topic, const std::string& payload) {
    Serial.print("MQTT Message - Topic: ");
    Serial.print(topic.c_str());
    Serial.print(", Payload: ");
    Serial.println(payload.c_str());

    if (topic == Config::MQTT_TOPIC_COMMAND && payload == "open") {
        if (_state == AppState::IDLE) {
            Serial.println("Remote open command received");
            _display.showMessage("Remote Open");
            transitionTo(AppState::DOOR_OPENING);
            _servo.openAsync(Config::Servo::OPEN_ANGLE,
                [this]() { onDoorOpened(); });
        }
    }
}

void AppController::onDoorOpened() {
    Serial.println("Door opened, returning to idle");
    _display.showMessage("Door Opened");
    transitionTo(AppState::IDLE);

    // TODO: 上报开门记录到云端
    // _mqtt.publish("door/status", "opened");
}

bool AppController::isCardAuthorized(const std::string& uid) {
    for (const auto& card : _authorizedCards) {
        if (card == uid) {
            return true;
        }
    }
    return false;
}

void AppController::transitionTo(AppState newState) {
    Serial.print("State: ");
    Serial.print(static_cast<int>(_state));
    Serial.print(" -> ");
    Serial.println(static_cast<int>(newState));

    _state = newState;
}
