# Pin Connections

Board: Arduino Uno

## Motor control

| Motor channel | Input A | Input B |
|---|---:|---:|
| Motor 1 | D4 | D5 |
| Motor 2 | D6 | D7 |
| Motor 3 | D9 | D10 |
| Motor 4 | D11 | D12 |

The sketches assume a motor driver with two direction inputs per motor channel. The exact driver model and power wiring were not specified. Never connect DC motors directly to Arduino GPIO pins.

## Ultrasonic sensor

| Sensor pin | Arduino Uno |
|---|---:|
| TRIG | D2 |
| ECHO | D3 |

These pins are actively used in the obstacle-avoidance sketch. The LiFi sketch declares them but does not measure distance.

## LiFi / optical receiver

| Receiver signal | Arduino Uno |
|---|---:|
| Analog output | A0 |

Power and ground depend on the receiver module; its exact model was not specified.

## Notes
- No LiDAR pins, library, or interface appear in the supplied code.
- Confirm actual wiring and module voltage requirements before powering the robot.
