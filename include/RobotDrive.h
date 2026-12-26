// The drivetrain common to all three builds.
#pragma once

#include <DifferentialDrive.h>

#include "BoardPins.h"

inline DifferentialDrive makeRobotDrive() {
  return DifferentialDrive(
      MotorChannel(pins::kMotorEnA, pins::kMotorIn1, pins::kMotorIn2),
      MotorChannel(pins::kMotorEnB, pins::kMotorIn3, pins::kMotorIn4));
}
