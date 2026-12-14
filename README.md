# Autonomous Obstacle-Avoiding Robot Car

Arduino Uno 4WD robot that drives on its own and avoids obstacles using a servo-scanned ultrasonic sensor.

**Team:** Riyaan Sheth (2409365), Manit Aravind (2409933)
**Course:** Enterprise Grade Connected Device Application: Self-Driving Cars, Semester V, ATLAS SkillTech University
**Guide:** Prof. Mayank Srivastava
**Project:** P16, AI-based Collision Avoidance Robot (reactive layer)

## How it works

Sense, decide, act, in a loop:

1. Measure distance ahead with the HC-SR04 (invalid or missing echoes are never treated as free space).
2. Path clear (more than 40 cm): drive forward at speed 190/255.
3. Otherwise: active brake (90 ms reverse pulse), back off 250 ms, look right (20°) and left (160°) with the servo.
4. Pivot towards the side with more free space (full power, 550 ms), then repeat.

## Hardware

| Part | Connection |
|---|---|
| Arduino Uno R3 | main controller |
| HW-130 motor shield (2 x L293D, Adafruit v1 compatible) | stacked on the Uno |
| HC-SR04 ultrasonic sensor | Trig A0, Echo A1 |
| SG90 servo | SER2 header (pin 9) |
| 4 x DC gear motors | right side M1 + M2, left side M3 + M4 (M2 and M4 reversed in software) |
| 5 V USB power bank | shield EXT_PWR terminals |

## Build and upload

1. Install the Arduino IDE and the **Adafruit Motor Shield library (AFMotor)**.
2. Open `obstacle_car/obstacle_car.ino`, select board **Arduino Uno** and the correct port.
3. Close the Serial Monitor, then upload. Distances print at 9600 baud.

All tunable values (`SAFE_DIST`, `CRUISE_SPEED`, `TURN_SPEED`, `TURN_TIME`, motor `FLIP` flags) are at the top of the sketch.
