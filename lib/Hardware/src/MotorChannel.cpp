#include "MotorChannel.h"

#include <Arduino.h>

void MotorChannel::begin() {
  pinMode(enablePin_, OUTPUT);
  pinMode(forwardPin_, OUTPUT);
  pinMode(reversePin_, OUTPUT);
  setSpeed(0);
}

void MotorChannel::setSpeed(int16_t speed) {
  speed = constrain(speed, -255, 255);
  digitalWrite(forwardPin_, speed > 0 ? HIGH : LOW);
  digitalWrite(reversePin_, speed < 0 ? HIGH : LOW);
  analogWrite(enablePin_, abs(speed));
}
