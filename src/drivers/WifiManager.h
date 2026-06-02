#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <string>

class WifiManager {
public:
    /// @brief 启动 WiFi 连接（非阻塞）
    /// @param ssid     WiFi SSID
    /// @param password WiFi 密码
    void begin(const char* ssid, const char* password);

    /// @brief 检查 WiFi 是否已连接
    bool isConnected();

    /// @brief 获取本机 IP 地址字符串
    std::string getLocalIP();

    /// @brief 获取 WiFi 状态码（WL_CONNECTED / WL_DISCONNECTED / ...）
    int getStatus();

private:
    std::string _ssid;
};

#endif
