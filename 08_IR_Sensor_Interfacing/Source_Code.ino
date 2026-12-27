/*
 * Experiment 08: IR Obstacle Sensor Interfacing (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation — IR module assumed)
 *
 * Hardware Connections:
 *   3V3     -> IR Module VCC (verify module supports 3.3V)
 *   GND     -> IR Module GND
 *   GPIO 19 -> IR Module OUT (typical Active-LOW logic)
 *   GPIO 25 -> 220 Ohm (R1) -> LED1 (Green) -> GND
 */

const uint8_t IR_PIN  = 19;          // Digital input from IR sensor OUT
const uint8_t LED_PIN = 25;          // Obstacle indicator LED

int lastState = -1;

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("ESP32 Exp 08: IR Obstacle Sensor ready.");
}

void loop() {
  int irValue = digitalRead(IR_PIN); // LOW = Obstacle, HIGH = Clear

  if (irValue != lastState) {
    if (irValue == LOW) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("Status: OBSTACLE DETECTED");
    } else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("Status: PATH CLEAR");
    }
    lastState = irValue;
  }
  delay(100);
}
