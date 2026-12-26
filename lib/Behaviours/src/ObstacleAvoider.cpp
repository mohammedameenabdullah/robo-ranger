#include "ObstacleAvoider.h"

WheelSpeeds ObstacleAvoider::update(uint32_t nowMs, uint16_t distanceCm) {
  const uint32_t elapsed = nowMs - enteredAtMs_;  // safe across millis() wrap

  switch (state_) {
    case State::Cruise:
      if (distanceCm <= config_.thresholdCm) enter(State::Pause, nowMs);
      break;
    case State::Pause:
      if (elapsed >= config_.pauseMs) enter(State::Reverse, nowMs);
      break;
    case State::Reverse:
      if (elapsed >= config_.reverseMs) enter(State::Turn, nowMs);
      break;
    case State::Turn:
      if (elapsed >= config_.turnMs) enter(State::Cruise, nowMs);
      break;
  }
  return speedsForState();
}

void ObstacleAvoider::enter(State state, uint32_t nowMs) {
  state_ = state;
  enteredAtMs_ = nowMs;
}

WheelSpeeds ObstacleAvoider::speedsForState() const {
  const int16_t cruise = config_.cruiseSpeed;
  switch (state_) {
    case State::Cruise:
      return {cruise, cruise};
    case State::Reverse:
      return {static_cast<int16_t>(-cruise), static_cast<int16_t>(-cruise)};
    case State::Turn:
      return config_.turnSpeeds;
    case State::Pause:
      break;
  }
  return kStopped;
}
