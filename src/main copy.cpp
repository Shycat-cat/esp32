// #include <Arduino.h>
// #include <Wire.h>
// #include <MFRC522_I2C.h>
// #include <WiFi.h>
// #include <Adafruit_SSD1306.h>
// #include <PubSubClient.h>
// #include <ESP32Servo.h>
// #include <vector>
// using namespace std;

// constexpr int BAUD = 115200;

// // MRFC 参数
// constexpr int GPIO_21 = 21;
// constexpr int GPIO_22 = 22;

// constexpr uint8_t RC522_I2C_ADDRESS = 0x28;
// constexpr int RST_PIN = -1; // 4线模块没有独立RST

// // OLED 参数
// constexpr int OLED_SDA = 16;
// constexpr int OLED_SCL = 17;

// constexpr int SCREEN_WIDTH = 128;
// constexpr int SCREEN_HEIGHT = 64;
// constexpr int OLED_RESET = -1;
// constexpr int SCREEN_ADDRESS = 0x3C;

// const char* ssid = "ZT";
// const char* password = "ZT230321@";

// // 舵机参数
// constexpr int SERVO_PIN = 13;

// // MQTT 参数
// const char* MQTT_SERVER = "192.168.110.10";  // 如 "192.168.1.100"（不能用 localhost）
// const int MQTT_PORT = 1883;
// const char* MQTT_USER = "admin";      // 无密码则留空
// const char* MQTT_PASSWORD = "";      // 无密码则留空
// const char* MQTT_CLIENT_ID = "esp32_d18368cb";  // 需唯一
// const char* MQTT_TOPIC_COMMAND = "door/command/open";   // 远程开门指令


// // MQTT 客户端 -- 通过 wifi 来联网
// WiFiClient wifiClient;
// PubSubClient mqttClient(wifiClient);

// // 创建MFRC522 对象
// MFRC522_I2C mfrc522(RC522_I2C_ADDRESS, RST_PIN);

// // 创建一个新的 OLED 总线实例
// TwoWire I2C_OLED = TwoWire(1);

// // 创建OLED 对象
// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &I2C_OLED, OLED_RESET);

// // 创建一个 舵机对象
// Servo servo;

// vector<string> cards;

// // ========== 函数声明 ==========
// void connectWiFi();
// void connectMQTT();
// void mqttCallback(char* topic, byte* payload, unsigned int length);
// void openDoor();
// // void displayMessage(const char* line1, const char* line2);
// // string readCardUID();
// // void addCardToList(string cardUID);
// // void showCardList();

// // 1.连接 wifi
// void connectWiFi() {
//   display.println("wifi 初始化中....");
//   // 初始化 wifi 连接
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   display.println("wifi connect success...,Ip:");
//   display.print(WiFi.localIP());
//   display.println();
//   display.display();
// }

// // 2. MQTT 回调函数（收到消息时触发）
// void mqttCallback(char* topic, byte* payload, unsigned int length) {
//   string message;
//   for (byte i = 0; i < length; i++)
//   {
//      message += (char)payload[i];
//   }
//   Serial.println(("收到消息: " + message).c_str());

//   Serial.println(("Topic：" + String(topic)).c_str());

//   // 判断是否开门的指令
//   if (String(topic) == MQTT_TOPIC_COMMAND && message == "open") {
//     Serial.println("执行远程开门");
//     openDoor();
//     display.clearDisplay();
//     display.setCursor(10, 20);
//     display.println("Remote");

//     display.setCursor(10, 40);
//     display.println("Door opened");
//     display.display();
//   }
// }

// // 3.连接 mqtt
// void connectMQTT() {
//   mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
//   // 设置回调函数
//   mqttClient.setCallback(mqttCallback);
//   Serial.println("正在连接mqtt...");

//   while (! mqttClient.connected())
//   {
//     // 尝试连接 mqtt
//     if (mqttClient.connect(MQTT_CLIENT_ID))
//     {
//       Serial.println("mqtt连接成功...");
//       // 订阅主题
//       mqttClient.subscribe(MQTT_TOPIC_COMMAND);
//       Serial.println("已订阅主题: ");
//       Serial.println(MQTT_TOPIC_COMMAND);
//     } else {
//       Serial.println("失败，错误码: ");
//       Serial.print(mqttClient.state());
//       delay(3000);
//     }
//   }
// }

// // 4.开门--舵机转向 60°
// void openDoor() {
//   servo.write(0);      // 先回位
//   delay(300);
//   servo.write(60);     // 开门
//   delay(1000);
//   servo.write(0);      // 关门
//   delay(300);
// }

// void setup()
// {
//   display.setTextSize(1);
//   display.setTextColor(SSD1306_WHITE);
//   display.setCursor(20, 40);
//   Serial.begin(BAUD);

//   delay(1000);

//   // 读卡器
//   Wire.begin(GPIO_21, GPIO_22);

//   // 初始化新的 I2C 总线 (OLED)
//   I2C_OLED.begin(OLED_SDA, OLED_SCL);
  
//   // 初始化舵机，绑定针脚
//   servo.attach(SERVO_PIN, 500, 2500);

//   // 初始化 OLED 显示屏
//   if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
//   {
//     Serial.print("初始化失败");
//     for (;;)
//       ;
//   }

//   // 初始化 wifi
//   connectWiFi();

//   display.display();
//   delay(100);
//   display.clearDisplay();

//   // 初始化读卡器
//   Serial.println("正在初始化 RC522...");
//   mfrc522.PCD_Init();

//   Serial.println("正在读取 RC522 版本...");
//   // 调试用
//   mfrc522.PCD_DumpVersionToSerial();

//   Serial.println("RC522 已就绪，等待刷卡...");
// }

// void loop()
// {
//   // 1. 保持 MQTT 连接
//   if (!mqttClient.connected()) {
//     connectMQTT();
//   }
//   mqttClient.loop();

//   display.setTextColor(SSD1306_WHITE);
//   display.setTextSize(1);
//   // display.setCursor(10, 4);

//   if (cards.size() == 0)
//   {
//     display.setCursor(0, 0);
//     display.println("No cards stored");
//     display.println("Swipe a card to add");
//   }

//   display.display(); // 刷新屏幕

//   // 检测是否有新卡
//   if (!mfrc522.PICC_IsNewCardPresent())
//   {
//     delay(50);
//     return;
//   }

//   // 读取卡片 UID
//   if (!mfrc522.PICC_ReadCardSerial())
//   {
//     delay(50);
//     return;
//   }

//   string cardUID;

//   for (byte i = 0; i < mfrc522.uid.size; i++)
//   {
//     if (mfrc522.uid.uidByte[i] < 0x10)
//     {
//       cardUID += "0";
//     }

//     char buffer[4];
//     sprintf(buffer, "%02X", mfrc522.uid.uidByte[i]); // 转成两位十六进制
//     cardUID += buffer;
//     if (i < mfrc522.uid.size - 1)
//     {
//       cardUID += " ";
//     }
//   }

//   Serial.println(cardUID.c_str());

//   // 输出到屏幕
//   display.clearDisplay();
//   display.setCursor(20, 30);
//   display.println(cardUID.c_str());
  
//   servo.write(0);
//   delay(500);
//   // 刷一次卡转动舵机 180°
//   servo.write(60);
//   delay(500);
//   servo.write(0);
//   display.println("Servo turn 90");

//   display.display();

//   bool exists = false;
//   for (string card : cards)
//   {
//     if (card == cardUID)
//     {
//       exists = true;
//       break;
//     }
//   }

//   if (!exists)
//   {
//     cards.push_back(cardUID);
//     Serial.println("已添加新卡");
//   }

//   for (int i = 0; i < cards.size(); i++)
//   {
//     Serial.print(i + 1);
//     Serial.print(": ");
//     Serial.print(cards[i].c_str());
//     Serial.println();
//   }

//   // 停止当前卡片通信，准备下一次读取
//   mfrc522.PICC_HaltA();
//   delay(500);
// }