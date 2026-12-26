#pragma once

#include <stdint.h>

// One H-bridge channel of the L298N, driving one DC motor.
class MotorChannel {
 public:
  MotorChannel(uint8_t enablePin, uint8_t forwardPin, uint8_t reversePin)
      : enablePin_(enablePin), forwardPin_(forwardPin), reversePin_(reversePin) {}

  void begin();

  // -255 (full reverse) to 255 (full forward). Zero lets the motor coast.
  void setSpeed(int16_t speed);

 private:
  uint8_t enablePin_;
  uint8_t forwardPin_;
  uint8_t reversePin_;
};
