# Mosquito Breeding Risk Detector

An Arduino Uno project that detects conditions for mosquito breeding: wet soil, water and stagnant water.

## Components
- Arduino Uno
- HC-SR04 ultrasonic sensor
- Soil moisture sensor
- Water level sensor

## Wiring
| Sensor | Pin | Arduino |
|---|---|---|
| HC-SR04 | TRIG | 9 |
| HC-SR04 | ECHO | 10 |
| Soil moisture | SIG | A0 |
| Water level | SIG | A1 |

All sensors: VCC to 5V, GND to GND.

## How to run
1. Open the .ino file in Arduino IDE
2. Select Arduino Uno and your port
3. Upload
4. Open Serial Monitor at 9600 baud

## Risk levels
- Low: no conditions detected
- Medium: 1-2 conditions
- High: wet soil + water + stagnant for 10 seconds

## Author
Ermishe
