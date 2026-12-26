#include "DifferentialDrive.h"

void DifferentialDrive::begin() {
  left_.begin();
  right_.begin();
}

void DifferentialDrive::drive(const WheelSpeeds& speeds) {
  left_.setSpeed(speeds.left);
  right_.setSpeed(speeds.right);
}
