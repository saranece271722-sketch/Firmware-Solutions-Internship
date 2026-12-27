/*
 * Experiment 03: Multiple LED Blinking / 4-LED Chaser (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   GPIO 25 -> 220 Ohm -> LED1 (Red)
 *   GPIO 26 -> 220 Ohm -> LED2 (Yellow)
 *   GPIO 27 -> 220 Ohm -> LED3 (Green)
 *   GPIO 14 -> 220 Ohm -> LED4 (Blue)
 *   GND     -> Common Cathode Bus
 */

const uint8_t LED_PINS[] = {25, 26, 27, 14};
const size_t NUM_LEDS = sizeof(LED_PINS) / sizeof(LED_PINS[0]);
const unsigned long CHASE_MS = 200;

void setAllLeds(uint8_t state) {
  for (size_t i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], state);
  }
}

void setup() {
  Serial.begin(115200);
  for (size_t i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.println("ESP32 Exp 03: 4-LED Chaser started.");
}

void loop() {
  // Forward sweep: LED1 -> LED4
  for (size_t i = 0; i < NUM_LEDS; i++) {
    setAllLeds(LOW);
    digitalWrite(LED_PINS[i], HIGH);
    delay(CHASE_MS);
  }

  // Reverse sweep: LED4 -> LED1
  for (int i = (int)NUM_LEDS - 2; i >= 1; i--) {
    setAllLeds(LOW);
    digitalWrite(LED_PINS[i], HIGH);
    delay(CHASE_MS);
  }

  // Flash all LEDs twice
  for (int f = 0; f < 2; f++) {
    setAllLeds(HIGH);
    delay(300);
    setAllLeds(LOW);
    delay(300);
  }
}
