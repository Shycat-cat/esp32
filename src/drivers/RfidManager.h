#ifndef RFID_MANAGER_H
#define RFID_MANAGER_H

#include <MFRC522_I2C.h>
#include <string>

class RfidManager {
public:
    /// @brief 初始化 RFID 读卡器（I2C 模式）
    /// @param sda I2C SDA 引脚
    /// @param scl I2C SCL 引脚
    /// @param i2cAddr MFRC522 I2C 地址，默认 0x28
    /// @param rstPin 复位引脚，-1 表示无独立 RST
    void begin(int sda, int scl, uint8_t i2cAddr = 0x28, int rstPin = -1);

    /// @brief 非阻塞检测是否有新卡靠近
    /// @return true 表示检测到卡片
    bool isCardPresent();

    /// @brief 读取卡片 UID（十六进制字符串，如 "DE AD BE EF"）
    /// @return UID 字符串，失败返回空串
    std::string readUID();

    /// @brief 停止当前卡片通信，准备下一次读取
    void halt();

private:
    MFRC522_I2C* _mfrc522 = nullptr;
    uint8_t _i2cAddr;
    int _rstPin;
};

#endif
