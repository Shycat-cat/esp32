#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <PubSubClient.h>
#include <WiFiClient.h>
#include <functional>
#include <string>

class MqttManager {
public:
    /// @brief MQTT 消息回调：topic, payload
    using Callback = std::function<void(const std::string& topic, const std::string& payload)>;

    /// @brief 初始化 MQTT 客户端（设置服务器地址和端口）
    /// @param server MQTT Broker 地址
    /// @param port   MQTT Broker 端口
    void begin(const char* server, int port);

    /// @brief 设置消息回调
    void setCallback(Callback cb);

    /// @brief 连接到 MQTT Broker
    /// @return true 连接成功
    bool connect(const char* clientId, const char* user = "", const char* password = "");

    /// @brief 订阅主题
    bool subscribe(const char* topic);

    /// @brief 发布消息
    bool publish(const char* topic, const char* payload);

    /// @brief 检查是否已连接
    bool isConnected();

    /// @brief 非阻塞循环：保持 MQTT 心跳 + 处理收消息
    void update();

private:
    WiFiClient _wifiClient;
    PubSubClient _mqttClient{_wifiClient};
    Callback _userCallback;

    /// @brief 内部桥接：PubSubClient 原始回调 → C++ 回调
    void _onMqttMessage(char* topic, byte* payload, unsigned int length);
};

#endif
