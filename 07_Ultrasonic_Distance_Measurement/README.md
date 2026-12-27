# Experiment 07 – Ultrasonic Distance Measurement Using ESP32

## 1. Aim
To measure the distance of an object using an ultrasonic sensor interfaced with an ESP32 development board.

## 2. Components Required
- ESP32 Development Board
- Ultrasonic Sensor
- Breadboard
- Jumper wires
- USB cable

## 3. Software Required
- Arduino IDE
- ESP32 Board Package

## 4. Circuit Diagram
Refer to `Circuit_Diagram.png` for the hardware connections.

## 5. Source Code
The ESP32 program is available in `Source_Code.ino`.

## 6. Working Principle
The ultrasonic sensor sends ultrasonic sound waves towards an object.

When the sound waves hit the object, they are reflected back to the sensor. The ESP32 measures the time taken for the echo to return and uses this information to calculate the distance.

The measured distance can be displayed through the Serial Monitor or another configured output.

## 7. Expected Output
The system measures the distance between the ultrasonic sensor and an object.

## 8. Learning Outcomes
- Understanding ultrasonic sensing.
- Interfacing sensors with ESP32.
- Understanding trigger and echo signals.
- Learning distance calculation using time measurement.
- Applying sensor interfacing in embedded systems.

## 9. Project Files

| File | Description |
|---|---|
| Circuit_Diagram.png | Hardware circuit |
| Source_Code.ino | ESP32 program |
| README.pdf | Experiment documentation |
| README.md | Experiment details |

---

**Internship:** Embedded Systems Internship  
**Organization:** Firmware Solutions  
**Platform:** ESP32
