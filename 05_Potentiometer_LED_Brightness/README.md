# Experiment 05 – Potentiometer Controlled LED Brightness Using ESP32

## 1. Aim
To control the brightness of an LED using a potentiometer connected to an ESP32 development board.

## 2. Components Required
- ESP32 Development Board
- Potentiometer
- LED
- Current-limiting resistor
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
A potentiometer provides a variable analog voltage to the ESP32.

The ESP32 reads this analog input and uses the programmed logic to control the LED brightness through PWM (Pulse Width Modulation).

By rotating the potentiometer, the analog input changes, allowing the LED brightness to be adjusted.

## 7. Expected Output
The LED brightness changes according to the potentiometer position.

## 8. Learning Outcomes
- Understanding analog input using ESP32.
- Interfacing a potentiometer with a microcontroller.
- Understanding PWM (Pulse Width Modulation).
- Controlling LED brightness.
- Learning analog-to-digital conversion concepts.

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
