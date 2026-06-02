#include "config.h"
#include "app/AppController.h"

void setup() {
    auto& app = AppController::getInstance();
    app.begin();
}

void loop() {
    auto& app = AppController::getInstance();
    app.update();
    
    // 非阻塞延迟，给其他任务时间
    delay(Config::TASK_INTERVAL_MS);
}