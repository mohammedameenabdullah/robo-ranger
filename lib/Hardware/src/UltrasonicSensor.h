#pragma once

#include <stdint.h>

// HC-SR04 ultrasonic distance sensor.
class UltrasonicSensor {
 public:
  // Returned when no echo arrives. It compares as "very far away", so a
  // disconnected sensor looks the same as an open path.
  static constexpr uint16_t kNoEcho = UINT16_MAX;

  UltrasonicSensor(uint8_t trigPin, uint8_t echoPin)
      : trigPin_(trigPin), echoPin_(echoPin) {}

  void begin();

  // Blocks until the echo returns, or for about 25 ms if none does.
  uint16_t readCm();

 private:
  uint8_t trigPin_;
  uint8_t echoPin_;
};
