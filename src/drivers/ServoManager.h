#ifndef SERVO_MANAGER_H
#define SERVO_MANAGER_H

#include <ESP32Servo.h>
#include <functional>

class ServoManager {
public:    
    using Callback = std::function<void()>; 

    ServoManager(int pin, int minPulse = 500, int maxPulse = 2500);

    bool begin();
    void open(int angle);
    void close();
    bool isMoving() {
        return _isMoving;
    }

    void openAsync(int angle, Callback onComplete = nullptr);
    void update();

private:
    Servo _servo;
    int _pin;
    int _minPulse;
    int _maxPulse;
    int _targetAngle;
    bool _isMoving;
    unsigned long _actionStartTime;
    int _holdTime;
    Callback _onComplete;
};


#endif