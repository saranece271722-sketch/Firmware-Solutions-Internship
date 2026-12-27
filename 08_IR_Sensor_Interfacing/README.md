# Experiment 08 – IR Sensor Interfacing Using ESP32

## 1. Aim
To interface an Infrared (IR) sensor with an ESP32 development board and detect the presence of an object.

## 2. Components Required
- ESP32 Development Board
- IR Sensor Module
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
An IR sensor uses infrared light to detect objects.

The sensor emits infrared light. When an object is present, some of the emitted light may be reflected back to the receiver.

The sensor module processes this response and provides an output signal to the ESP32. The ESP32 reads the sensor output and performs the programmed operation.

## 7. Expected Output
The ESP32 detects the IR sensor output and responds according to the programmed logic when an object is detected.

## 8. Learning Outcomes
- Understanding infrared sensing.
- Interfacing an IR sensor with ESP32.
- Reading digital sensor signals.
- Understanding object detection.
- Learning basic sensor-based embedded system applications.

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
