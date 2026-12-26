#pragma once

#include <stdint.h>

// Signed speed per wheel: -255 (full reverse) to 255 (full forward).
// Every behaviour produces one of these and DifferentialDrive consumes it.
struct WheelSpeeds {
  int16_t left;
  int16_t right;
};

constexpr WheelSpeeds kStopped{0, 0};
