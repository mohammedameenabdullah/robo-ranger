#pragma once

#include <WheelSpeeds.h>

#include "MotorChannel.h"

// Two driven wheels plus a caster: steers by running the wheels at different
// speeds.
class DifferentialDrive {
 public:
  DifferentialDrive(const MotorChannel& left, const MotorChannel& right)
      : left_(left), right_(right) {}

  void begin();
  void drive(const WheelSpeeds& speeds);

 private:
  MotorChannel left_;
  MotorChannel right_;
};
