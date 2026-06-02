#include "MqttManager.h"

void MqttManager::begin(const char* server, int port) {
    _mqttClient.setServer(server, port);

    // 设置内部桥接回调
    _mqttClient.setCallback([this](char* topic, byte* payload, unsigned int length) {
        _onMqttMessage(topic, payload, length);
    });
}

void MqttManager::setCallback(Callback cb) {
    _userCallback = std::move(cb);
}

bool MqttManager::connect(const char* clientId, const char* user, const char* password) {
    if (strlen(user) > 0 && strlen(password) > 0) {
        return _mqttClient.connect(clientId, user, password);
    }
    return _mqttClient.connect(clientId);
}

bool MqttManager::subscribe(const char* topic) {
    return _mqttClient.subscribe(topic);
}

bool MqttManager::publish(const char* topic, const char* payload) {
    return _mqttClient.publish(topic, payload);
}

bool MqttManager::isConnected() {
    return _mqttClient.connected();
}

void MqttManager::update() {
    _mqttClient.loop();
}

// ---------- private ----------

void MqttManager::_onMqttMessage(char* topic, byte* payload, unsigned int length) {
    if (!_userCallback) return;

    std::string topicStr(topic);
    std::string payloadStr;
    payloadStr.reserve(length);
    for (unsigned int i = 0; i < length; i++) {
        payloadStr += static_cast<char>(payload[i]);
    }

    _userCallback(topicStr, payloadStr);
}
