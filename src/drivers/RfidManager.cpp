#include "RfidManager.h"
#include <Wire.h>
#include <cstdio>

void RfidManager::begin(int sda, int scl, uint8_t i2cAddr, int rstPin) {
    _i2cAddr = i2cAddr;
    _rstPin = rstPin;

    Wire.begin(sda, scl);
    _mfrc522 = new MFRC522_I2C(_i2cAddr, _rstPin);

    Serial.println("Initializing RC522...");
    _mfrc522->PCD_Init();

    // 调试：打印固件版本
    _mfrc522->PCD_DumpVersionToSerial();
    Serial.println("RC522 ready, waiting for card...");
}

bool RfidManager::isCardPresent() {
    if (!_mfrc522) return false;
    return _mfrc522->PICC_IsNewCardPresent();
}

std::string RfidManager::readUID() {
    if (!_mfrc522) return "";

    if (!_mfrc522->PICC_ReadCardSerial()) {
        return "";
    }

    std::string uid;
    for (byte i = 0; i < _mfrc522->uid.size; i++) {
        if (_mfrc522->uid.uidByte[i] < 0x10) {
            uid += "0";
        }
        char buf[4];
        snprintf(buf, sizeof(buf), "%02X", _mfrc522->uid.uidByte[i]);
        uid += buf;
        if (i < _mfrc522->uid.size - 1) {
            uid += " ";
        }
    }
    return uid;
}

void RfidManager::halt() {
    if (_mfrc522) {
        _mfrc522->PICC_HaltA();
    }
}
