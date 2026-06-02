// #include <Arduino.h>
// #include <BLEDevice.h>
// #include <BLEServer.h>
// #include <BLEUtils.h>
// #include <BLE2902.h>

// #define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
// #define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
// #define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// BLEServer *pServer = NULL;
// BLECharacteristic *pTxCharacteristic = NULL;
// bool deviceConnected = false;

// // 回调连接状态
// class MyServerCallbacks : public BLEServerCallbacks {
// 	void onConnect(BLEServer* pServer) {
//         deviceConnected = true;
//         Serial.print("连接成功");
//     }

//     void onDisconnect(BLEServer *pServer) {
//         deviceConnected = false;
//         Serial.print("断开连接");
//         // 重新广播
//         pServer->startAdvertising();
//         Serial.println("重新开始广播");
//     }
// };

// // 接收数据回调
// class MyCallbacks : public BLECharacteristicCallbacks {
//   void onWrite(BLECharacteristic *pCharacteristic) {
//     // 获取接收到的数据（std::string 类型）
//     std::string rxValue = pCharacteristic->getValue();

//     if (rxValue.length() > 0) {
//       // 打印到串口（需要转换成 const char*）
//       Serial.print("📱 收到手机消息: ");
//       Serial.println(rxValue.c_str());
      
//       // 回复消息
//       if (pTxCharacteristic != NULL && deviceConnected) {
//         std::string reply = "收到: " + rxValue;
//         pTxCharacteristic->setValue(reply);
//         pTxCharacteristic->notify();
//         Serial.print("📤 已回复: ");
//         Serial.println(reply.c_str());
//       }
//     }
//   }
// };

// void setup() {
//   Serial.begin(115200);
//   Serial.println("🚀 ESP32 BLE 双向通信启动中...");

//   // 初始化 BLE 设备，设置广播名称
//   BLEDevice::init("ESP32_BLE_UART");
  
//   // 创建 BLE 服务器
//   pServer = BLEDevice::createServer();
//   pServer->setCallbacks(new MyServerCallbacks());
  
//   // 创建服务
//   BLEService *pService = pServer->createService(SERVICE_UUID);
  
//   // 创建 TX 特征（ESP32 → 手机）
//   pTxCharacteristic = pService->createCharacteristic(
//     CHARACTERISTIC_UUID_TX,
//     BLECharacteristic::PROPERTY_NOTIFY
//   );
//   pTxCharacteristic->addDescriptor(new BLE2902());
  
//   // 创建 RX 特征（手机 → ESP32）
//   BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
//     CHARACTERISTIC_UUID_RX,
//     BLECharacteristic::PROPERTY_WRITE
//   );
//   pRxCharacteristic->setCallbacks(new MyCallbacks());
  
//   // 启动服务和广播
//   pService->start();
//   pServer->getAdvertising()->start();
  
//   Serial.println("✅ BLE 已启动，设备名称: ESP32_BLE_UART");
//   Serial.println("📱 请使用 nRF Connect 或 LightBlue 连接");
// }

// void loop() {
//   // 如果手机已连接，每 5 秒主动发送一次数据
//   if (deviceConnected) {
//     static unsigned long lastSendTime = 0;
//     static int counter = 0;
    
//     if (millis() - lastSendTime > 5000) {
//       // 使用 std::string 构建消息
//       std::string data = "Hello from ESP32 #" + std::to_string(counter++);
//       pTxCharacteristic->setValue(data);
//       pTxCharacteristic->notify();
//       Serial.print("📤 主动发送: ");
//       Serial.println(data.c_str());
//       lastSendTime = millis();
//     }
//   }
//   delay(100);
// }