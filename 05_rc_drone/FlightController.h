#ifndef FLIGHT_CONTROLLER_H
#define FLIGHT_CONTROLLER_H

#include <Arduino.h>

class FlightController {
  private:
    // Drone Motor Pins (Requires 4 for Quadcopter)
    uint8_t pinFrontLeft;
    uint8_t pinFrontRight;
    uint8_t pinBackLeft;
    uint8_t pinBackRight;

    // PID Error Tracking
    float pidPitch_P, pidPitch_I, pidPitch_D;
    float pidRoll_P, pidRoll_I, pidRoll_D;
    float previousPitchError, previousRollError;

    // Internal methods
    void calculatePID(float targetPitch, float targetRoll, float currentPitch, float currentRoll);
    void applyMotorMixing(float baseThrottle);

  public:
    FlightController(uint8_t fl, uint8_t fr, uint8_t bl, uint8_t br);
    void begin();
    
    // Core flight loop to be called constantly in loop()
    void updateFlightDynamics(float throttle, float targetPitch, float targetRoll, float currentPitch, float currentRoll);
};

#endif
