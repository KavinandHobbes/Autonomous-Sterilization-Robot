# Autonomous Sterilization Robot (Proof of Concept)

Arduino Uno-based mobile robotics proof of concept exploring ultrasonic obstacle avoidance and LiFi-based optical command reception.

**Scope:** The supplied firmware demonstrates robot movement and control only. It does not implement sterilization hardware or cycles. LiDAR, SLAM, mapping, localization, and path planning are not implemented.

## Included sketches

### Ultrasonic obstacle avoidance
`code/ultrasonic_obstacle_avoidance.ino`
- Measures distance with an ultrasonic trigger/echo sensor.
- Moves forward when no obstacle is detected within 30 cm.
- Stops and randomly turns left or right when an obstacle is detected.
- Controls four DC motors through a motor driver.

### LiFi receiver control
`code/lifi_robot_receiver.ino`
- Reads optical signals through an analog receiver on A0.
- Decodes a five-byte packet: start marker, command, duration, checksum, end marker.
- Supports forward, backward, left, right, and stop.
- Stops motors if no valid command arrives for three seconds.
- The duration byte is received and printed but is not used to time movement.

The supplied LiFi code is receiver-side only; transmitter firmware was not provided.

## Hardware identified
- Arduino Uno
- Four DC motors and a motor driver (exact model unspecified)
- Ultrasonic sensor (TRIG D2, ECHO D3) in the obstacle-avoidance sketch
- Optical receiver connected to A0 in the LiFi sketch

The LiFi sketch declares ultrasonic pins but does not read the sensor. No LiDAR sensor or LiDAR interface appears in either sketch.

## Uploading
1. Open the desired `.ino` file in Arduino IDE.
2. Select Arduino Uno and the correct port.
3. Verify actual wiring and motor-driver pin mapping.
4. Upload one sketch at a time.

See [`pin_connections.md`](pin_connections.md) for the pin assignments.

## Limitations and future scope
This is a proof of concept, not a complete autonomous sterilization robot. The supplied code has no UV lamp, disinfectant system, sterilization control, LiDAR, SLAM, localization, or mapped path planning. These may be explored as future extensions, not represented as implemented features.
