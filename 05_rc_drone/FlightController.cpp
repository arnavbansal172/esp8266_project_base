#include "FlightController.h"

// PID Tuning Constants (Requires physical testing to tune perfectly so the drone doesn't wobble)
const float Kp = 1.3;
const float Ki = 0.04;
const float Kd = 0.8;

// Stores the final PID output mapped for motors
float pitchPIDOutput = 0;
float rollPIDOutput = 0;

FlightController::FlightController(uint8_t fl, uint8_t fr, uint8_t bl, uint8_t br) {
    pinFrontLeft = fl;
    pinFrontRight = fr;
    pinBackLeft = bl;
    pinBackRight = br;
}

void FlightController::begin() {
    pinMode(pinFrontLeft, OUTPUT);
    pinMode(pinFrontRight, OUTPUT);
    pinMode(pinBackLeft, OUTPUT);
    pinMode(pinBackRight, OUTPUT);

    // Ensure motors are 0% PWM on boot so it doesn't instantly fly into your face!
    analogWrite(pinFrontLeft, 0);
    analogWrite(pinFrontRight, 0);
    analogWrite(pinBackLeft, 0);
    analogWrite(pinBackRight, 0);
}

void FlightController::calculatePID(float targetPitch, float targetRoll, float currentPitch, float currentRoll) {
    // 1. Calculate Error (Where we want to be vs Where gravity says we are)
    float pitchError = targetPitch - currentPitch;
    float rollError = targetRoll - currentRoll;

    // 2. Proportional (Current Error)
    pidPitch_P = Kp * pitchError;
    pidRoll_P = Kp * rollError;

    // 3. Integral (Accumulated Past Error - Helps if drone is slightly heavy on one side)
    pidPitch_I += Ki * pitchError;
    pidRoll_I += Ki * rollError;

    // 4. Derivative (Rate of Change - Prevents overshoot/wobbling)
    pidPitch_D = Kd * (pitchError - previousPitchError);
    pidRoll_D = Kd * (rollError - previousRollError);

    // 5. Total Output
    pitchPIDOutput = pidPitch_P + pidPitch_I + pidPitch_D;
    rollPIDOutput = pidRoll_P + pidRoll_I + pidRoll_D;

    // Save state for next mathematical loop
    previousPitchError = pitchError;
    previousRollError = rollError;
}

void FlightController::applyMotorMixing(float baseThrottle) {
    // Prevent math errors if throttle is too low (drone shouldn't try to balance if it's on the ground)
    if (baseThrottle < 100) {
        analogWrite(pinFrontLeft, 0);
        analogWrite(pinFrontRight, 0);
        analogWrite(pinBackLeft, 0);
        analogWrite(pinBackRight, 0);
        return;
    }

    // Quadcopter X-Configuration Motor Mixing Logic
    // Front Left motor tilts the drone backwards and right
    int speedFL = baseThrottle + pitchPIDOutput + rollPIDOutput;
    
    // Front Right motor tilts the drone backwards and left
    int speedFR = baseThrottle + pitchPIDOutput - rollPIDOutput;
    
    // Back Left motor tilts the drone forwards and right
    int speedBL = baseThrottle - pitchPIDOutput + rollPIDOutput;
    
    // Back Right motor tilts the drone forwards and left
    int speedBR = baseThrottle - pitchPIDOutput - rollPIDOutput;

    // Constrain PWM purely to ESP8266 limits (0-1023)
    speedFL = constrain(speedFL, 0, 1023);
    speedFR = constrain(speedFR, 0, 1023);
    speedBL = constrain(speedBL, 0, 1023);
    speedBR = constrain(speedBR, 0, 1023);

    // Physically spin the 4 coreless motors!
    analogWrite(pinFrontLeft, speedFL);
    analogWrite(pinFrontRight, speedFR);
    analogWrite(pinBackLeft, speedBL);
    analogWrite(pinBackRight, speedBR);
}

void FlightController::updateFlightDynamics(float throttle, float targetPitch, float targetRoll, float currentPitch, float currentRoll) {
    calculatePID(targetPitch, targetRoll, currentPitch, currentRoll);
    applyMotorMixing(throttle);
}
