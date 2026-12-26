// Build 3: driven from a phone over an HC-05 Bluetooth module.
#include <Arduino.h>
#include <RemoteControl.h>
#include <SoftwareSerial.h>

#include "BoardPins.h"
#include "RobotDrive.h"

namespace {
constexpr int16_t kSpeed = 170;
constexpr uint32_t kBluetoothBaud = 9600;  // HC-05 default in data mode

DifferentialDrive robotDrive = makeRobotDrive();
SoftwareSerial bluetooth(pins::kBluetoothRx, pins::kBluetoothTx);
RemoteControl remote(kSpeed);
}  // namespace

void setup() {
  Serial.begin(9600);
  robotDrive.begin();
  bluetooth.begin(kBluetoothBaud);
}

void loop() {
  while (bluetooth.available() > 0) {
    const char command = static_cast<char>(bluetooth.read());
    if (remote.handle(command)) {
      robotDrive.drive(remote.speeds());
      Serial.println(command);
    }
  }
}
