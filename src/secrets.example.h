#ifndef SECRETS_H
#define SECRETS_H

// ============================================================
// 密钥配置文件模板
// 使用方法：复制此文件为 secrets.h，填入你的真实配置
//   cp src/secrets.example.h src/secrets.h
//
// secrets.h 已在 .gitignore 中，不会被提交到 Git
// ============================================================

// ---------- WiFi ----------
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"

// ---------- MQTT Broker ----------
#define MQTT_SERVER     "192.168.1.100"         // MQTT 服务器 IP
#define MQTT_PORT       1883
#define MQTT_USER       "admin"                 // 用户名（无则留空）
#define MQTT_PASSWORD   ""                      // 密码（无则留空）
#define MQTT_CLIENT_ID  "esp32_door_lock_001"   // 客户端 ID，需唯一

#endif
