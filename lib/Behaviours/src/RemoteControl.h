#pragma once

#include "WheelSpeeds.h"

// Maps the phone app's single-character commands (F, B, L, R, S) to wheel
// speeds. The last valid command stays in effect until the next one.
class RemoteControl {
 public:
  explicit RemoteControl(int16_t speed) : speed_(speed) {}

  // Returns false, leaving the speeds unchanged, for anything that is not a
  // command. Some apps send line endings after each character.
  bool handle(char command);

  WheelSpeeds speeds() const { return speeds_; }

 private:
  int16_t speed_;
  WheelSpeeds speeds_ = kStopped;
};
