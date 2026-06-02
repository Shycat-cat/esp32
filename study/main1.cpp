// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>

// #define SCREEN_WIDTH 128
// #define SCREEN_HEIGHT 64
// #define OLED_RESET -1
// #define SCREEN_ADDRESS 0x3C

// int counter = 0;
// int arr[8];
// int lastNewValue = 0;  // 记录最后一个新值
// int shiftCount = 0;     // 记录移位次数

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
//     display.setTextColor(SSD1306_WHITE);
//     display.setTextSize(1);
    
//     // 绘制所有标签
//     for (int i = 0; i < 8; i++)
//     {
//         display.setCursor(0, i * 8);
//         display.print("arr[");
//         display.print(i);
//         display.print("]: ");
//         display.print("0");  // 初始值
//     }
    
//     display.display();
// }

// void updateSingleValue(int index, int newValue)
// {
//     // 只更新指定位置的数字
//     display.fillRect(40, index * 8, 80, 8, SSD1306_BLACK);  // 擦除旧数字
//     display.setCursor(40, index * 8);
//     display.print(newValue);
//     display.display();  // 立即刷新
// }

// void loop()
// {
//     counter++;
    
//     int len = sizeof(arr) / sizeof(arr[0]);
    
//     if (counter <= 8)
//     {
//         arr[counter - 1] = counter;
//         updateSingleValue(counter - 1, counter);  // 只更新新添加的位置
//     }
//     else
//     {
//         // 需要移位：先清除第一个位置
//         updateSingleValue(0, arr[1]);  // 第一个位置变成原来的第二个值
        
//         // 左移数组
//         for (int i = 0; i < len - 1; i++)
//         {
//             arr[i] = arr[i + 1];
//             if (i > 0)  // 除了第一个已经更新过的位置
//             {
//                 updateSingleValue(i, arr[i]);
//             }
//         }
        
//         arr[len - 1] = counter;
//         updateSingleValue(len - 1, counter);  // 更新最后一个位置
//     }
    
//     Serial.print("计数: ");
//     Serial.println(counter);
    
//     delay(50);
// }