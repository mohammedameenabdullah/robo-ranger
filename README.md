# Robo Ranger

In March 2026 I went to the D.A.R.E. (Drone and Robotics Electrical) workshop at
Jamia Millia Islamia, run by the Department of Electrical Engineering. Over two
days I built three robots on the same small two-wheeled car:

1. a **line follower** that tracks black tape on a white floor
2. an **obstacle avoider** that backs away when something gets too close
3. a **Bluetooth car** driven from a phone

The car only ever ran one of these at a time, so this repo has three separate
builds. I've since reorganised the workshop code so that they share the same motor
code and wiring, and only the sensor changes between them.

## Parts

- Arduino Nano (ATmega328P)
- L298N motor driver
- 2 BO gear motors with wheels, plus a caster
- 7.4 V battery and a switch
- 2 IR sensors, an HC-SR04 ultrasonic sensor, or an HC-05 Bluetooth module,
  depending on the build
- 1 kΩ and 2 kΩ resistors (Bluetooth build only)

## Wiring

The motor side is the same on all three:

| L298N | ENA | IN1 | IN2 | IN3 | IN4 | ENB |
|---|---|---|---|---|---|---|
| Nano | D9 | D4 | D5 | D7 | D8 | D10 |

The left motor goes on OUT1/OUT2 and the right motor on OUT3/OUT4.

A few things to watch for:

- Take the ENA and ENB jumpers off the L298N, otherwise speed control won't work.
- Leave the 5V regulator jumper on, because the L298N powers the Nano.
- Switch the battery off before plugging in USB.
- If a wheel spins the wrong way, swap that motor's two wires.

### Line follower

![Line follower wiring](docs/wiring/line_follower.svg)

Both sensors sit over the tape. If one of them slips off, the car steers back
towards the other. If both lose the line, it stops.

The sensors should be 5-10 mm off the ground. Turn the small potentiometer on each
one until its LED is on over white and off over black. There's a 2 second wait at
power-on so you can put the car down on the track.

### Obstacle avoider

![Obstacle avoider wiring](docs/wiring/obstacle_avoider.svg)

The car drives forward until it sees something within 20 cm. Then it stops,
reverses for a moment, turns right and carries on.

It prints the distance in cm over serial, which helps when checking the sensor.
`65535` means no echo came back. The code treats that as a clear path, so make sure
the sensor is working before you let the car go.

### Bluetooth car

![Bluetooth car wiring](docs/wiring/bluetooth_control.svg)

Pair your phone with `HC-05` (the PIN is usually `1234` or `0000`) and use an app
like BT Car Controller. It listens for single letters: `F` forward, `B` back, `L`
left, `R` right and `S` stop.

The car keeps doing the last thing it was told, even if the connection drops, so
stay close enough to grab it.

## Running it

You'll need [PlatformIO](https://platformio.org/install). Pick a build and upload:

```sh
pio run -e line_follower -t upload
pio run -e obstacle_avoider -t upload
pio run -e bluetooth_control -t upload
```

If the upload fails with "not in sync", your Nano probably has the newer
bootloader. Change `board` to `nanoatmega328new` in `platformio.ini`.

Speeds and timings are at the top of each `main.cpp`, and the pins are in
`include/BoardPins.h`.

The code that decides how to move is in `lib/Behaviours`, separate from the motor
and sensor code in `lib/Hardware`. That means it can be tested without the car:

```sh
pio test -e native
```

## What changed since the workshop

Each robot originally had its own motor pins, which overlapped with the other
robots' sensors. I moved them all to one layout. I also fixed the line follower's
steering, since the slides contradicted each other on which way to turn, and
stopped the obstacle avoider from reacting when the sensor simply misses an echo.

## Certificate

![Certificate of participation](docs/certificate/dare-r1-certificate.jpg)

Thanks to our trainers, Mohammad Sadique and Ahmar, and to the faculty who
organised the workshop.
