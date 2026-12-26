#include "LineSensor.h"

#include <Arduino.h>

void LineSensor::begin() { pinMode(pin_, INPUT); }

bool LineSensor::isOnLine() const { return digitalRead(pin_) == LOW; }
