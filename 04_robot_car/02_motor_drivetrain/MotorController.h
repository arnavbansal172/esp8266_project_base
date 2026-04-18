#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>

class MotorController {
  private:
    // Left Motor Pins
    uint8_t pinLeftFwd;
    uint8_t pinLeftRev;
    
    // Right Motor Pins
    uint8_t pinRightFwd;
    uint8_t pinRightRev;

    // Helper functions for safely mapping speed to PWM ranges
    void configurePins();
    void setMotorSpeed(uint8_t pinFwd, uint8_t pinRev, int speed);

  public:
    // Constructor allows passing the exact GPIO pins later depending on hardware (L298N vs L293D)
    MotorController(uint8_t leftF, uint8_t leftR, uint8_t rightF, uint8_t rightR);
    
    // Core initializing routine
    void begin();
    
    // The main Drive function parsing joystick floats (-1.0 to 1.0) into Differential Drive logic
    void differentialDrive(float throttleAxis, float steeringAxis);
};

#endif
