#include "RemoteControl.h"

bool RemoteControl::handle(char command) {
  const int16_t forward = speed_;
  const int16_t reverse = -speed_;

  switch (command) {
    case 'F': speeds_ = {forward, forward}; return true;
    case 'B': speeds_ = {reverse, reverse}; return true;
    case 'L': speeds_ = {reverse, forward}; return true;  // spin left
    case 'R': speeds_ = {forward, reverse}; return true;  // spin right
    case 'S': speeds_ = kStopped; return true;
    default: return false;
  }
}
