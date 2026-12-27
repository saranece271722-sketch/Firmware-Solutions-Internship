/*
 * Experiment 01: Single LED Blinking (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   GPIO 25 -> 220 Ohm Resistor -> LED1 Anode (+)
 *   GND     -> LED1 Cathode (-)
 *
 * Board Setup:
 *   Arduino IDE -> Tools -> Board -> ESP32 Arduino -> "ESP32 Dev Module"
 *   External Libraries: None required
 */

const uint8_t LED_PIN = 25;         // Safe general-purpose output pin (3.3V logic)
const unsigned long BLINK_MS = 1000; // Half-period delay in milliseconds (1 second)

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);         // Configure GPIO 25 as a digital output
  digitalWrite(LED_PIN, LOW);       // Start with LED safely OFF
  Serial.println("ESP32 Exp 01: Single LED Blinking started on GPIO 25.");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);      // Drive GPIO 25 to 3.3V -> LED ON
  Serial.println("LED State: ON");
  delay(BLINK_MS);                  // Hold HIGH state for 1000 ms

  digitalWrite(LED_PIN, LOW);       // Drive GPIO 25 to 0V -> LED OFF
  Serial.println("LED State: OFF");
  delay(BLINK_MS);                  // Hold LOW state for 1000 ms
}
