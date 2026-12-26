#include "LineFollower.h"

WheelSpeeds LineFollower::decide(bool leftOnLine, bool rightOnLine) const {
  if (leftOnLine && rightOnLine) return {speed_, speed_};
  if (rightOnLine) return {speed_, 0};  // line is to the right: steer right
  if (leftOnLine) return {0, speed_};   // line is to the left: steer left
  return kStopped;                      // end of track, or line lost
}
