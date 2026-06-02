# 🔐 ESP32 Smart Door Lock

基于 ESP32 的智能门禁系统 —— RFID 刷卡 + MQTT 远程控制 + OLED 状态显示。

> 🎓 简历项目 | C++ / Arduino / PlatformIO / IoT

---

## 功能特性

| 功能 | 说明 |
|------|------|
| 🔑 **RFID 刷卡开门** | MFRC522 读卡器，白名单授权验证 |
| 📡 **MQTT 远程开门** | 支持手机/服务器远程下发开门指令 |
| 🖥️ **OLED 实时显示** | SSD1306 显示系统状态、卡片 UID |
| 🔧 **舵机驱动门锁** | 非阻塞异步控制，自动复位 |
| 🧠 **状态机架构** | 6 状态 FSM：初始化→WiFi→MQTT→空闲→开门→错误 |

## 硬件清单

| 模块 | 型号 | 数量 |
|------|------|------|
| 主控 | ESP32 DevKit v1 | 1 |
| RFID 读卡器 | MFRC522 (I2C 版) | 1 |
| OLED 屏 | SSD1306 128×64 (I2C) | 1 |
| 舵机 | SG90 / MG996R | 1 |
| 卡片 | Mifare Classic 1K (S50) | 2+ |

## 接线图

```
ESP32                  MFRC522 (I2C)
├── GPIO 21 (SDA) ──── SDA
├── GPIO 22 (SCL) ──── SCL
├── 3.3V         ──── VCC
└── GND          ──── GND

ESP32                  SSD1306 OLED
├── GPIO 16 (SDA) ──── SDA
├── GPIO 17 (SCL) ──── SCL
├── 3.3V         ──── VCC
└── GND          ──── GND

ESP32                  舵机
├── GPIO 13      ──── 信号线（橙）
├── 5V           ──── 电源（红）
└── GND          ──── 地线（棕）
```

## 软件架构

```
src/
├── main.cpp                  # 入口：setup() / loop()
├── config.h                  # 非敏感配置（引脚、角度、超时等）
├── secrets.example.h         # 密钥模板（已提交）
├── secrets.h                 # 真实密钥（gitignore）
├── app/
│   ├── AppController.h/.cpp  # 应用主控：状态机 + 业务逻辑（单例）
│   └── Events.h              # 事件定义（预留）
├── drivers/
│   ├── RfidManager.h/.cpp    # RFID 读卡驱动（MFRC522_I2C）
│   ├── MqttManager.h/.cpp    # MQTT 通信驱动（PubSubClient）
│   ├── DisplayManager.h/.cpp # OLED 显示驱动（SSD1306）
│   ├── ServoManager.h/.cpp   # 舵机驱动（异步非阻塞）
│   └── WifiManager.h/.cpp    # WiFi 连接管理
└── models/
    └── CardInfo.h            # 卡片数据模型（预留）
```

**设计模式：**
- **单例模式** — AppController 全局唯一实例
- **状态机** — 6 状态管理：`INIT → WIFI → MQTT → IDLE → DOOR_OPENING → ERROR`
- **依赖注入** — 回调函数注入（Lambda）
- **非阻塞异步** — 舵机动作不阻塞主循环

## 快速开始

### 1. 环境准备

- [PlatformIO IDE](https://platformio.org/install) (VS Code 插件)
- 或 [PlatformIO Core CLI](https://docs.platformio.org/en/latest/core/installation.html)

### 2. 克隆项目

```bash
git clone <your-repo-url>
cd ESP32
```

### 3. 配置密钥

```bash
# 复制密钥模板
cp src/secrets.example.h src/secrets.h

# 编辑 src/secrets.h，填入你的 WiFi 和 MQTT 信息
```

### 4. 编译 & 烧录

```bash
# PlatformIO CLI
pio run --target upload

# 或通过 VS Code：点击底部 PlatformIO: Upload
```

### 5. 查看串口日志

```bash
pio device monitor --baud 115200
```

## MQTT 远程开门

向以下 Topic 发送 `open` 即可远程开门：

```
Topic: door/command/open
Payload: open
```

测试命令（使用 mosquitto_pub）：

```bash
mosquitto_pub -h <MQTT_SERVER> -t "door/command/open" -m "open"
```

## 待优化

- [ ] 授权卡列表持久化（EEPROM / NVS）
- [ ] 开门记录上报云端（MQTT）
- [ ] OTA 固件升级
- [ ] Web 管理面板
- [ ] 未授权刷卡告警

## 开源协议

MIT License
