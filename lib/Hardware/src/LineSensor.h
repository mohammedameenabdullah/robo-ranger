#pragma once

#include <stdint.h>

// Digital IR reflectance module. Black absorbs IR and reads LOW.
// If your module is inverted, flip the comparison in isOnLine().
class LineSensor {
 public:
  explicit LineSensor(uint8_t pin) : pin_(pin) {}

  void begin();
  bool isOnLine() const;

 private:
  uint8_t pin_;
};
