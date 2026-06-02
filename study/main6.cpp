// #include <Arduino.h>
// #include <WiFi.h>

// using namespace std;

// void setup()
// {
//   Serial.begin(115200);

//   // 设置 wifi 模式
//   WiFi.mode(WIFI_STA);

//   // 之后可以用 WiFi.SSID(i) 和 WiFi.RSSI(i) 来获取每个热点的名字和信号强度。
//   // 寻找附近所有的 wifi
//   int allWiFi = WiFi.scanNetworks();

//   Serial.print("找到 ");
//   Serial.print(allWiFi);
//   Serial.print(" 个WiFi");
//   Serial.println();
//   for (int i = 0; i < allWiFi; i++)
//   {
//     Serial.printf("WiFi名称:%s, WiFi信号:%d", WiFi.SSID(i), WiFi.RSSI(i));
//     Serial.println();
//   }

//   // 启动 wifi 连接
//   WiFi.begin("ZT", "ZT230321@");
//   Serial.println("正在连接 WiFi...");

//   // 循环检查，每次都要重新读取状态
//   int maxRetries = 20; // 最多尝试 20 次（10秒）
//   while (WiFi.status() != WL_CONNECTED && maxRetries > 0)
//   {
//     delay(500);
//     Serial.print(".");
//     maxRetries--;
//   }
//   Serial.println(); // 换行

//   switch (WiFi.status())
//   {
//   case WL_CONNECTED:
//     Serial.println("已连接");
//     break;
//   case WL_NO_SSID_AVAIL:
//     Serial.println("找不到 WiFi");
//     break;
//   case WL_CONNECT_FAILED:
//     Serial.println("连接失败，密码可能错了");
//     break;
//   }

//   configTime(8 * 3600, 0, "pool.ntp.org");
//   Serial.println("正在同步时间...");

//   // 3. 等待同步成功
//   struct tm timeinfo;
//   while (!getLocalTime(&timeinfo))
//   {
//     Serial.print(".");
//     delay(1000);
//   }
//   Serial.println();

//   char buffer[30];
//   strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
//   Serial.print("当前时间: ");
//   Serial.println(buffer);
// }

// void loop()
// {
//   delay(1000);
// }