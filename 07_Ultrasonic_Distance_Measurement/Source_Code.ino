/*
 * Experiment 07: Ultrasonic Distance Measurement — HC-SR04 (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation — HC-SR04 assumed)
 *
 * CRITICAL 5V PROTECTION:
 *   HC-SR04 ECHO outputs 5V! Use a voltage divider:
 *     ECHO (5V) -> 1k Ohm (R1) -> GPIO 17 (3.33V max)
 *                                 GPIO 17 -> 2k Ohm (R2) -> GND
 *
 * Other Connections:
 *   5V (VIN) -> HC-SR04 VCC
 *   GND      -> HC-SR04 GND
 *   GPIO 16  -> HC-SR04 TRIG
 */

const uint8_t TRIG_PIN = 16;
const uint8_t ECHO_PIN = 17;
const unsigned long ECHO_TIMEOUT_US = 30000; // 30 ms timeout (~5 m max)

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  Serial.println("ESP32 Exp 07: HC-SR04 Distance Measurement ready.");
}

void loop() {
  // Send a clean 10 us trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure round-trip echo pulse duration in microseconds
  unsigned long durationUs = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (durationUs == 0) {
    Serial.println("Out of range / no echo received.");
  } else {
    float distanceCm = (durationUs * 0.0343f) / 2.0f;
    if (distanceCm < 2.0f || distanceCm > 400.0f) {
      Serial.println("Reading outside valid HC-SR04 range (2-400 cm).");
    } else {
      Serial.printf("Echo: %lu us | Distance: %.1f cm\n", durationUs, distanceCm);
    }
  }
  delay(500);
}
