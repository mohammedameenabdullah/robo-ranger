#include "UltrasonicSensor.h"

#include <Arduino.h>

namespace {
constexpr uint32_t kEchoTimeoutUs = 25000;  // about 4 m, the sensor's limit
constexpr uint32_t kRoundTripUsPerCm = 58;  // sound covers 0.034 cm per us
}  // namespace

void UltrasonicSensor::begin() {
  pinMode(trigPin_, OUTPUT);
  pinMode(echoPin_, INPUT);
  digitalWrite(trigPin_, LOW);
}

uint16_t UltrasonicSensor::readCm() {
  digitalWrite(trigPin_, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin_, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin_, LOW);

  const uint32_t echoUs = pulseIn(echoPin_, HIGH, kEchoTimeoutUs);
  return echoUs == 0 ? kNoEcho : static_cast<uint16_t>(echoUs / kRoundTripUsPerCm);
}
