#pragma once

#include <stdint.h>

#include "WheelSpeeds.h"

// Drives forward until something is too close, then pauses, reverses, spins
// right and carries on. Timed with timestamps rather than delay(), so update()
// never blocks.
class ObstacleAvoider {
 public:
  struct Config {
    uint16_t thresholdCm;
    uint16_t pauseMs;
    uint16_t reverseMs;
    uint16_t turnMs;
    int16_t cruiseSpeed;
    WheelSpeeds turnSpeeds;
  };

  explicit ObstacleAvoider(const Config& config) : config_(config) {}

  // Distance only matters while cruising; it is ignored mid-manoeuvre.
  WheelSpeeds update(uint32_t nowMs, uint16_t distanceCm);

  bool isCruising() const { return state_ == State::Cruise; }

 private:
  enum class State : uint8_t { Cruise, Pause, Reverse, Turn };

  void enter(State state, uint32_t nowMs);
  WheelSpeeds speedsForState() const;

  Config config_;
  State state_ = State::Cruise;
  uint32_t enteredAtMs_ = 0;
};
