#include "MotorController.h"

MotorController::MotorController(uint8_t leftF, uint8_t leftR, uint8_t rightF, uint8_t rightR) {
    pinLeftFwd = leftF;
    pinLeftRev = leftR;
    pinRightFwd = rightF;
    pinRightRev = rightR;
}

void MotorController::begin() {
    configurePins();
    // Ensure all motors are STOPPED immediately on boot for safety!
    setMotorSpeed(pinLeftFwd, pinLeftRev, 0);
    setMotorSpeed(pinRightFwd, pinRightRev, 0);
}

void MotorController::configurePins() {
    pinMode(pinLeftFwd, OUTPUT);
    pinMode(pinLeftRev, OUTPUT);
    pinMode(pinRightFwd, OUTPUT);
    pinMode(pinRightRev, OUTPUT);
}

void MotorController::setMotorSpeed(uint8_t pinFwd, uint8_t pinRev, int speed) {
    // Speed should be bounded between -1023 (Reverse Max) and 1023 (Forward Max)
    // ESP8266 uses 10-bit PWM by default (0-1023)
    
    if (speed > 1023) speed = 1023;
    if (speed < -1023) speed = -1023;

    if (speed > 0) {
        // Moving FORWARD
        analogWrite(pinFwd, speed);
        analogWrite(pinRev, 0); 
    } else if (speed < 0) {
        // Moving REVERSE
        analogWrite(pinFwd, 0);
        analogWrite(pinRev, -speed); // Math: Negative times negative is positive PWM
    } else {
        // STOPPED (Active Braking)
        analogWrite(pinFwd, 0);
        analogWrite(pinRev, 0);
    }
}

// Applies math to mix Throttle (Y axis) and Steering (X axis)
void MotorController::differentialDrive(float throttleAxis, float steeringAxis) {
    
    // Calculate raw Left and Right motor speeds as floats (-1.0 to 1.0)
    float leftSpeedFloat = throttleAxis + steeringAxis;
    float rightSpeedFloat = throttleAxis - steeringAxis;

    // Normalize values so they don't exceed 1.0 or fall below -1.0
    // (E.g., maximum forward AND maximum right turn = 2.0 left motor, which is physically impossible)
    float maxFloat = max(abs(leftSpeedFloat), abs(rightSpeedFloat));
    if (maxFloat > 1.0) {
        leftSpeedFloat /= maxFloat;
        rightSpeedFloat /= maxFloat;
    }

    // Convert mapped floats to 10-bit PWM Integers (0 to 1023)
    int finalLeftPWM = (int)(leftSpeedFloat * 1023.0);
    int finalRightPWM = (int)(rightSpeedFloat * 1023.0);

    // Write signals physically to the ESP hardware!
    setMotorSpeed(pinLeftFwd, pinLeftRev, finalLeftPWM);
    setMotorSpeed(pinRightFwd, pinRightRev, finalRightPWM);
}
