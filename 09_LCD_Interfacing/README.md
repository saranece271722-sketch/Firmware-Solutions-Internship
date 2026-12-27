# Experiment 09 – LCD Interfacing Using ESP32

## 1. Aim
To interface an LCD display with an ESP32 development board and display text using a programmed application.

## 2. Components Required
- ESP32 Development Board
- LCD Display Module
- I2C Interface Module (if used)
- Breadboard
- Jumper wires
- USB cable

## 3. Software Required
- Arduino IDE
- ESP32 Board Package
- Required LCD Library

## 4. Circuit Diagram
Refer to `Circuit_Diagram.png` for the hardware connections.

## 5. Source Code
The ESP32 program is available in `Source_Code.ino`.

## 6. Working Principle
The ESP32 communicates with the LCD display using the configured communication interface.

The program sends commands and character data to the display. The LCD receives this information and displays the programmed text.

If an I2C interface is used, communication takes place through the SDA and SCL lines.

## 7. Expected Output
The LCD displays the text or information programmed into the ESP32.

## 8. Learning Outcomes
- Understanding LCD interfacing.
- Interfacing display modules with ESP32.
- Understanding basic display communication.
- Learning about I2C communication, if used.
- Displaying information through an embedded system.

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
