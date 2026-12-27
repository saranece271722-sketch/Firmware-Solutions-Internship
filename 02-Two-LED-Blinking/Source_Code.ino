/*
 * Experiment 02: Two LED Blinking (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   GPIO 25 -> 220 Ohm (R1) -> LED1 Red Anode (+)
 *   GPIO 26 -> 220 Ohm (R2) -> LED2 Green Anode (+)
 *   GND     -> Common Cathode (-) for LED1 and LED2
 */

const uint8_t LED1_PIN = 25;         // Red LED output pin
const uint8_t LED2_PIN = 26;         // Green LED output pin
const unsigned long STEP_MS = 500;   // Half-second step duration

void setup() {
  Serial.begin(115200);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  Serial.println("ESP32 Exp 02: Two LED Blinking initialized.");
}

void loop() {
  // Phase 1: Alternating blinking (3 cycles)
  Serial.println("Phase: Alternating");
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, LOW);
    delay(STEP_MS);

    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, HIGH);
    delay(STEP_MS);
  }

  // Phase 2: Simultaneous blinking (2 cycles)
  Serial.println("Phase: Simultaneous");
  for (int i = 0; i < 2; i++) {
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, HIGH);
    delay(STEP_MS);

    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    delay(STEP_MS);
  }
}
