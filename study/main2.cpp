// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>
// #include <iostream>
// #include <random>
// using namespace std; 

// void drawProgressBar(int x, int y, int width, int percent);


// #define SCREEN_WIDTH 128
// #define SCREEN_HEIGHT 64
// #define OLED_RESET -1
// #define SCREEN_ADDRESS 0x3C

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
    
//     // 1.要求：在屏幕上显示你的学号、姓名拼音、当前日期（分行显示）
//     // 预期效果：
//     // ID: 2024001
//     // Name: ZhangSan
//     // Date: 2024-01-15

//     // string ID = "2024001";
//     // string Name = "ZhangSan";
//     // string Date = "2024-01-15";

//     // display.setCursor(0,10);
//     // display.print("ID:");
//     // display.println(ID.c_str());

//     // display.setCursor(0,25);
//     // display.print("Name:");
//     // display.println(Name.c_str());
    
//     // display.setCursor(0,40);
//     // display.print("Date:");
//     // display.println(__DATE__);

//     // 2.要求：定义 int、float、char、bool 类型变量，显示它们的值和占用字节数
//     // 预期效果：
//     // int:100 (4 bytes)
//     // float:3.14 (4 bytes)
//     // char:A (1 bytes)
//     // bool:1 (1 bytes)

//     // int num = 100;
//     // float num2 = 3.14;
//     // char A;
//     // bool b;

//     // display.setCursor(0, 10);
//     // display.print("int:100");
//     // display.print("(");
//     // display.print(sizeof(num));
//     // display.print(" bytes)");

//     // display.setCursor(0, 20);
//     // display.print("float:3.14");
//     // display.print("(");
//     // display.print(sizeof(num2));
//     // display.print(" bytes)");

//     // display.setCursor(0, 30);
//     // display.print("char:A");
//     // display.print("(");
//     // display.print(sizeof(A));
//     // display.print(" bytes)");

//     // display.setCursor(0, 40);
//     // display.print("bool:1");
//     // display.print("(");
//     // display.print(sizeof(b));
//     // display.print(" bytes)");


//     // 3.要求：定义包含5个温度的数组（如 {23.5, 24.0, 22.8, 25.1, 23.9}），显示所有温度及平均值
//     // 预期效果：
//     // T1:23.5 
//     // T2:24.0
//     // T3:22.8 
//     // T4:25.1
//     // T5:23.9
//     // Avg:23.86
//     // float tem[5] = {23.5, 24.0, 22.8, 25.1, 23.9};
//     // int len = sizeof(tem) / sizeof(tem[0]);
//     // float total;
//     // for (int i = 0; i < len; i++)
//     // {
//     //     display.printf("T%d:%.2f \n", i+1, tem[i]);
//     //     total += tem[i];
//     // }
//     // display.printf("Total: %.2f \n", total);
//     // display.printf("Avg: %.2f", (total / len));

//     // 4.要求：模拟温控系统，根据温度显示不同图标
//     // < 18°C: 显示 ❄️ "Cold"
//     // 18-26°C: 显示 ✅ "Normal"
//     // 26°C: 显示 🔥 "Hot"
//     // random_device rd;
//     // mt19937 gen(rd());
//     // uniform_int_distribution<> dis(18,26);
//     // int tmp = dis(gen);
//     // if (tmp < 18) {
//     //     display.print(" Cold");
//     // } else if (tmp >= 18 && tmp < 26) {
//     //     display.print(" Normal");
//     // } else {
//     //     display.print(" Hot");
//     // }

//     // 5.要求：显示0-100的偶数，每行显示5个，使用不同循环实现（for, while, do-while）
//     // 预期效果：
//     // 0 2 4 6 8
//     // 10 12 14 16 18
//     // ...

//     // int count = 0;
//     // for (size_t i = 0; i < 100; i++)
//     // {
//     //     if (i % 2 == 0) {
//     //         count++;
//     //         if (count <= 5) {
//     //             display.print(i);
//     //             display.print(" ");
//     //             if (count == 5) {
//     //                 display.println();
//     //                 count = 0;
//     //             }
//     //         }
//     //     }
//     // }

//     // int i = 0;
//     // while (i < 100)
//     // {
//     //     i++;
//     //     if (i % 2 == 0) {
//     //         display.print(i);
//     //         display.print(" ");
//     //         if (i % 5 == 0) {
//     //             display.println();
//     //         }
//     //     }
//     // }

//     // 6.要求：创建函数绘制进度条 drawProgressBar(x, y, width, percent)，主循环中百分比从0到100变化
    

//     display.display();
// }

// void loop()
// {
//     for (int percent = 0; percent <= 100; percent++) {
//         drawProgressBar(10, 20, 100, percent);
//         delay(50);  // 每次变化等待50ms，看到动画效果
//     }
    
//     delay(1000);  // 到达100%后等待1秒
// }

// void drawProgressBar(int x, int y, int width, int percent) {
//     // 限制percent范围在0-100之间
//     if (percent < 0) percent = 0;
//     if (percent > 100) percent = 100;
    
//     // 计算填充宽度（百分比映射到像素宽度）
//     int fillWidth = map(percent, 0, 100, 0, width);
    
//     // 画背景框（深灰色）
//     display.drawRect(x, y, width, 10, WHITE);
    
//     // 画填充部分（蓝色）
//     display.fillRect(x, y, fillWidth, 10, WHITE);
    
//     // 显示百分比文字（白色）
//     display.setCursor(x + width + 5, y);
//     display.setTextColor(WHITE);
//     display.printf("%d%%", percent);
//     display.display();
// }