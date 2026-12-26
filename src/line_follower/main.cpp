// Build 1: follows a black line on a white surface using two IR sensors.
#include <Arduino.h>
#include <LineFollower.h>
#include <LineSensor.h>

#include "BoardPins.h"
#include "RobotDrive.h"

namespace {
constexpr int16_t kSpeed = 65;             // PWM; 60-100 is a sensible range
constexpr uint32_t kStartupDelayMs = 2000;  // time to place it on the track
constexpr uint32_t kLoopPeriodMs = 10;

DifferentialDrive robotDrive = makeRobotDrive();
LineSensor leftSensor(pins::kIrLeft);
LineSensor rightSensor(pins::kIrRight);
const LineFollower follower(kSpeed);
}  // namespace

void setup() {
  robotDrive.begin();
  leftSensor.begin();
  rightSensor.begin();
  delay(kStartupDelayMs);
}

void loop() {
  robotDrive.drive(follower.decide(leftSensor.isOnLine(), rightSensor.isOnLine()));
  delay(kLoopPeriodMs);
}
