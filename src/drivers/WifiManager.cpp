#include "WifiManager.h"

void WifiManager::begin(const char* ssid, const char* password) {
    _ssid = ssid;

    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
}

bool WifiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

std::string WifiManager::getLocalIP() {
    return WiFi.localIP().toString().c_str();
}

int WifiManager::getStatus() {
    return static_cast<int>(WiFi.status());
}
