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

// void drawThermometer(int temp);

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

// void loop()
// {
//     // 清屏
//     display.clearDisplay();
//     // 1. 画点
//     // display.drawPixel(10, 10, SSD1306_WHITE);

//     // 2. 画线
//     // display.drawLine(20,20, 60,20, SSD1306_WHITE);

//     // 3. 画矩形框（空心）
//     // display.drawRect(20, 20, 40, 30, SSD1306_WHITE);

//     // 4. 画填充矩形（实心）
//     // display.fillRect(20, 20, 50, 30, SSD1306_WHITE);

//     // 5. 画圆角矩形
//     // display.drawRoundRect(20, 20, 60, 30, 5, SSD1306_WHITE);

//     // 6. 画圆
//     // display.drawCircle(20, 20, 10, SSD1306_WHITE);

//     // 7. 画三角形
//     // display.drawTriangle(40, 10, 20, 40, 60, 40, SSD1306_WHITE);

//     // // 画一个笑脸
//     // display.drawCircle(64, 32, 30, SSD1306_WHITE);
//     // // 左眼
//     // display.fillCircle(55, 20, 5,SSD1306_WHITE);
//     // // 右眼
//     // display.fillCircle(75, 20, 5, SSD1306_WHITE);
//     // // 嘴巴
//     // // display.drawLine(60, 50, 70, 50, SSD1306_WHITE);
//     // // for (int x = 44; x <= 84; x++) {
//     // //     // 抛物线方程 y = a(x-h)² + k
//     // //     int dx = x - 64;
//     // //     int y = 38 + (dx * dx) / 60;
//     // //     display.drawPixel(x, y, SSD1306_WHITE);
//     // // }

//     // 画一个温度计图标


//      for (int temp = 0; temp <= 100; temp += 5) {
//         display.clearDisplay();
//         drawThermometer(temp);
//         display.display();
//         delay(1000);
//     }
    

//     // 画一个电池图标
//     // display.drawRect(10, 32, 60, 12, SSD1306_WHITE);
//     // display.fillRect(10, 34, 20, 8, SSD1306_WHITE);
//     // display.drawRect(69, 34, 10, 8, SSD1306_WHITE);

//     // display.display();
//     // delay(1000);
// }

// void drawThermometer(int temp) {
//     // 限制温度范围
//     temp = constrain(temp, 0, 100);
    
//     // 外框
//     display.drawRect(58, 8, 12, 46, SSD1306_WHITE);
//     display.fillCircle(64, 56, 7, SSD1306_WHITE);
    
//     // 液柱
//     int liquidHeight = map(temp, 0, 100, 0, 40);
//     if (liquidHeight > 0) {
//         display.fillRect(60, 52 - liquidHeight, 8, liquidHeight, SSD1306_WHITE);
//     }
    
//     // 温度数字
//     display.setCursor(74, 28);
//     display.print(temp);
//     display.print("C");
// }