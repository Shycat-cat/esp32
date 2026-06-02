// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>
// #include <iostream>
// #include <random>
// using namespace std; 

// #define SCREEN_WIDTH 128
// #define SCREEN_HEIGHT 64
// #define OLED_RESET -1
// #define SCREEN_ADDRESS 0x3C

// void battery(int level);

// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// void setup()
// {
//     Serial.begin(115200);
//     Wire.begin(21, 22);

//     if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
//     {
//         Serial.println("SSD1306初始化失败");
//         for (;;)
//             ;
//     }

//     display.clearDisplay();
//     display.setTextSize(1);
//     display.setTextColor(SSD1306_WHITE);
    
//     display.setCursor(20, 49);
//     display.print("running....");
//     display.display();
// }

// void loop() {
//     for (int i = 0; i <= 100; i += 20)
//     {
//         display.clearDisplay();
//         battery(i);
//         delay(1000);
//     }
// }

// void battery(int level) {
//     // 电池框体
//     display.drawRect(15, 20, 40, 10, SSD1306_WHITE);
//     // 电池内部
//     int segments = map(level, 0, 100, 0, 5);
//     int segmentWidth = 7;
//     for (size_t i = 0; i < segments; i++)
//     {
//         int x = 16 + i * 8;
//         display.fillRect(x, 21, 7, 8, SSD1306_WHITE);
//     }
    
//     // 正极
//     display.fillRect(55, 23, 5, 3, SSD1306_WHITE);

//     display.setTextSize(1);
//     display.setTextColor(SSD1306_WHITE);
//     display.setCursor(30, 50);
//     display.print(level);
//     display.print("%");
//     display.display();
//     delay(1000);
// }