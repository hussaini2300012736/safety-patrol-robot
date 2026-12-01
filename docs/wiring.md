# Wiring

![Wiring schematic](wiring-schematic.svg)

![Power wiring](power.svg)

## Power

Two separate supplies. Their grounds are joined.

| From | To | Note |
|---|---|---|
| 6×AA holder, red (+) | L298N `+12V` | Accepts 9V fine |
| 6×AA holder, black (−) | L298N `GND` | |
| L298N `GND` | Uno `GND` | Common ground, required |
| L298N `5V` terminal | nothing | Leave empty |
| 9V battery (DC jack clip) | Uno DC jack | Or a power bank over USB. Unplug the 9V battery while uploading code. |
| Sensor 5V and GND | Shield `V` and `G` pins | Each pin on the shield has an `S` / `V` / `G` row |

Never connect more than 5V to the Uno `5V` pin, shield `V` pins, or any sensor, servo or HC-06 supply pin.

## Pin map

| Module | Module pin | Uno pin | Note |
|---|---|---|---|
| HC-06 | TXD | D2 | |
| | RXD | D3 | D3 → 1k → RXD, RXD → 2k → GND (voltage divider) |
| | VCC / GND | 5V / GND | |
| L298N | ENA | D5 | Remove the ENA jumper |
| | ENB | D6 | Remove the ENB jumper |
| | IN1, IN2 | D7, D8 | Left motors (OUT1, OUT2) |
| | IN3, IN4 | D9, D10 | Right motors (OUT3, OUT4) |
| HC-SR04 | Trig, Echo | A0, A1 | |
| Servo SG90 | Signal | D11 | Optional 470 µF capacitor across servo 5V and GND |
| Flame sensor | DO | D4 | |
| PIR HC-SR501 | OUT | D12 | |
| Water sensor | S | A3 | |
| Active buzzer | + / I/O | D13 | |
| RGB LED | R, G, B | A2, A4, A5 | Each through 220 Ω. Common pin to GND. |

Motors: the two left motors are wired in parallel to `OUT1` / `OUT2`, the two right motors to `OUT3` / `OUT4`. If one side spins backwards, swap its two `OUT` wires.

## Notes

- The sensor shield's own Bluetooth socket uses D0 / D1. The HC-06 is wired to D2 / D3 instead, so uploads are not blocked.
- The 6×AA pack gives about 9V, and the L298N drops roughly 2V, so the motors see about 7V.
