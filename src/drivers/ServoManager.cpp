#include "ServoManager.h"
#include "config.h"

ServoManager::ServoManager(int pin, int minPulse, int maxPulse)
    : _pin(pin), _minPulse(minPulse), _maxPulse(maxPulse),
      _targetAngle(0), _isMoving(false), _holdTime(0), _onComplete(nullptr) {}

bool ServoManager::begin() {
    return _servo.attach(_pin, _minPulse, _maxPulse);
}

void ServoManager::open(int angle) {
    _servo.write(angle);
}

void ServoManager::close() {
    _servo.write(0);
}

void ServoManager::openAsync(int angle, Callback onComplete) {
    _targetAngle = angle;
    _isMoving = true;
    _actionStartTime = millis();
    _holdTime = Config::Servo::HOLD_TIME_MS;
    _onComplete = onComplete;
    
    _servo.write(angle);  // 开始动作
}

void ServoManager::update() {
    if (!_isMoving) return;
    
    if (millis() - _actionStartTime >= _holdTime) {
        // 保持时间到，归位
        _servo.write(0);
        _isMoving = false;
        
        if (_onComplete) {
            _onComplete();
        }
    }
}