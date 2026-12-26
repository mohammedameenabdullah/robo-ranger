#pragma once

#include "WheelSpeeds.h"

// Two-sensor line following. Both sensors sit over the black line when the
// robot is centred, so a sensor that sees white has drifted off that side.
class LineFollower {
 public:
  explicit LineFollower(int16_t speed) : speed_(speed) {}

  WheelSpeeds decide(bool leftOnLine, bool rightOnLine) const;

 private:
  int16_t speed_;
};
