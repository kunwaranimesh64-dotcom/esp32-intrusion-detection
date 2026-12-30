# ESP32 Intrusion Detection System

## Overview
A beginner-friendly IoT security project built using ESP32, PIR motion detection and an IR obstacle detection sensor.

## Objectives
- Detect motion using a PIR sensor.
- Detect nearby obstacles using an IR sensor.
- Process sensor inputs using ESP32.
- Display monitoring information through Blynk.

## Components
- ESP32 development board
- PIR motion sensor
- IR obstacle detection sensor
- Breadboard
- Jumper wires
- USB cable

## Working Principle
The PIR sensor detects changes in infrared radiation caused by movement. The IR sensor detects nearby objects using reflected infrared light.

The ESP32 reads both sensor signals and sends monitoring updates to the connected Blynk dashboard.

## Software and Technologies
- Arduino IDE
- ESP32
- Embedded C++
- Blynk IoT

## Project Files
- `intrusion_detection.ino` – ESP32 firmware
- `README.md` – Project documentation

## Future Improvements
- Add buzzer-based alarms.
- Store detection history.
- Improve dashboard data visualization.
- Add additional sensors.

## Learning Outcomes
- ESP32 GPIO programming
- Sensor interfacing
- Basic IoT communication
- Hardware troubleshooting
- Cloud dashboard integration

## Project Status
Working prototype / development.
