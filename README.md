# Safety Patrol Robot

A Bluetooth-controlled 4WD Arduino Uno robot car with an autonomous obstacle-avoidance mode, a guard mode and fire / water / motion alerts. Built for an embedded systems course project.

## Features

| Mode | What it does | LED |
|---|---|---|
| Manual | Drive from a phone: forward, back, left, right, stop. Auto-brake when an obstacle is closer than 20 cm. | Green |
| Auto | Drives forward, stops at an obstacle, scans left and right with a servo-mounted ultrasonic sensor, turns toward the open side. | Blue |
| Guard | Stays still and watches for motion with a PIR sensor. | Yellow |
| Alerts | Flame, water and motion events stop the car, set the LED red, sound the buzzer and send a message over Bluetooth. | Red |

While a fire or water alert is active, forward and turn commands are blocked. Reverse and stop still work so the car can back away.

## Hardware

Included in the 4WD robot car kit: Arduino Uno clone, sensor shield, L298N motor driver, HC-06 Bluetooth module, HC-SR04 ultrasonic sensor, SG90 servo, 4 DC motors with wheels, acrylic chassis.

Added to the kit:

- Flame sensor, PIR sensor (HC-SR501), water level sensor
- Active buzzer (5V), RGB LED (common cathode), 3 × 220 Ω resistors
- 1k and 2k resistors for the HC-06 RX voltage divider
- 6 × AA alkaline batteries in a 6-cell holder (9V) for the motors
- 9V battery with DC jack clip (or a power bank) for the Uno
- Optional: 470 µF capacitor on the servo supply

See [docs/wiring.md](docs/wiring.md) for the pin map and power wiring.

## Schematic

![Wiring schematic](docs/wiring-schematic.svg)

![Power wiring](docs/power.svg)

## Repository layout

```
firmware/safety_patrol_robot/   final sketch
tests/motor_test/               spins the motors forward, back, left, right
tests/bt_test/                  echoes characters received over Bluetooth
tests/sensor_test/              prints sensor values, cycles LED, buzzer and servo
docs/wiring.md                  pin map and power wiring
docs/wiring-schematic.svg       pin-level schematic
docs/power.svg                  power wiring diagram
```

## Build and test order

Wire and test one part at a time. Upload over USB with the 9V battery unplugged.

1. Power wiring, then upload `tests/motor_test`.
2. Add the HC-06, upload `tests/bt_test`, send a character from the phone.
3. Add the sensors, servo, buzzer and LED, upload `tests/sensor_test`, watch the Serial Monitor (9600 baud).
4. Upload `firmware/safety_patrol_robot` only when all sensors are connected. Unconnected input pins read random values and trigger false alerts.

Board: Arduino Uno. Libraries: `SoftwareSerial` and `Servo` (both ship with the Arduino IDE).

## Phone commands

Use an Android phone with a Bluetooth terminal app (for example Serial Bluetooth Terminal). HC-06 uses classic Bluetooth, which iPhones cannot connect to. Pair with PIN `1234` (or `0000`).

| Send | Action |
|---|---|
| `F` `B` `L` `R` `S` | Forward, back, left, right, stop (manual mode) |
| `A` | Auto mode |
| `G` | Guard mode |
| `M` | Manual mode |

Messages sent back to the phone: `FIRE DETECTED`, `WATER DETECTED`, `ALERT CLEARED`, `MOTION DETECTED`, `AUTO MODE`, `GUARD MODE`, `MANUAL MODE`.

## Tuning

Constants at the top of the final sketch:

| Constant | Purpose |
|---|---|
| `DRIVE_SPEED`, `TURN_SPEED` | Motor speed (0-255) |
| `STOP_DIST`, `AUTO_DIST` | Obstacle distance in cm for manual and auto mode |
| `LEFT_ANGLE`, `RIGHT_ANGLE` | Servo scan angles. Swap them if the car turns the wrong way. |
| `FLAME_ACTIVE` | Set to `HIGH` if the flame module is active-high |
| `WATER_THRESHOLD` | Water alert threshold (0-1023). Read values from `sensor_test`. |
| `COMMON_ANODE` | Set to `true` if the RGB LED common pin goes to 5V |

## Authors

Manizha Hussaini
