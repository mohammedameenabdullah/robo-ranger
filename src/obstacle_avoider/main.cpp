// Build 2: roams freely and steers away from anything within 20 cm.
#include <Arduino.h>
#include <ObstacleAvoider.h>
#include <UltrasonicSensor.h>

#include "BoardPins.h"
#include "RobotDrive.h"

namespace {
constexpr uint32_t kPingPeriodMs = 100;  // lets old echoes die away

const ObstacleAvoider::Config kConfig = {
    20,         // thresholdCm
    200,        // pauseMs
    400,        // reverseMs
    400,        // turnMs
    125,        // cruiseSpeed
    {100, -90}  // turnSpeeds: spin right
};

DifferentialDrive robotDrive = makeRobotDrive();
UltrasonicSensor sonar(pins::kUltrasonicTrig, pins::kUltrasonicEcho);
ObstacleAvoider avoider(kConfig);

uint16_t distanceCm = UltrasonicSensor::kNoEcho;
uint32_t lastPingMs = 0;
}  // namespace

void setup() {
  Serial.begin(9600);
  robotDrive.begin();
  sonar.begin();
  distanceCm = sonar.readCm();  // look before moving
  lastPingMs = millis();
}

void loop() {
  if (avoider.isCruising() && millis() - lastPingMs >= kPingPeriodMs) {
    lastPingMs = millis();
    distanceCm = sonar.readCm();
    Serial.println(distanceCm);
  }

  robotDrive.drive(avoider.update(millis(), distanceCm));
}
