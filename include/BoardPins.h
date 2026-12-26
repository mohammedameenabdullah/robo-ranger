// Pin map shared by all three builds. The motor wiring never changes; only the
// sensor or radio module does.
#pragma once

#include <stdint.h>

namespace pins {

// L298N motor driver. Channel A = left motor, channel B = right motor.
constexpr uint8_t kMotorEnA = 9;   // PWM
constexpr uint8_t kMotorIn1 = 4;
constexpr uint8_t kMotorIn2 = 5;
constexpr uint8_t kMotorIn3 = 7;
constexpr uint8_t kMotorIn4 = 8;
constexpr uint8_t kMotorEnB = 10;  // PWM

// Build 1: IR line sensors, used as digital inputs (A0 = 14, A1 = 15).
constexpr uint8_t kIrLeft = 14;
constexpr uint8_t kIrRight = 15;

// Build 2: HC-SR04 ultrasonic sensor.
constexpr uint8_t kUltrasonicTrig = 12;
constexpr uint8_t kUltrasonicEcho = 13;

// Build 3: HC-05 Bluetooth module, named from the Arduino's side.
constexpr uint8_t kBluetoothRx = 2;  // from HC-05 TXD
constexpr uint8_t kBluetoothTx = 3;  // to HC-05 RXD, through a voltage divider

}  // namespace pins
