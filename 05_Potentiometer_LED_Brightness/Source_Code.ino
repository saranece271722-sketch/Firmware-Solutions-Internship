/*
 * Experiment 05: Potentiometer-Based LED Brightness Control (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   POT Pin 1 (VCC)   -> ESP32 3V3  (NEVER connect to 5V!)
 *   POT Pin 2 (Wiper) -> GPIO 34 (ADC1_CH6, input-only)
 *   POT Pin 3 (GND)   -> GND
 *   GPIO 25           -> 220 Ohm (R1) -> LED1 (+) -> GND
 *
 * Note: Uses Arduino-ESP32 core v3.x LEDC API.
 */

const uint8_t POT_PIN = 34;          // ADC1_CH6 (0-3.3V safe)
const uint8_t LED_PIN = 25;          // PWM output pin
const uint32_t PWM_FREQ = 5000;      // 5 kHz flicker-free PWM
const uint8_t PWM_RES = 8;           // 8-bit duty cycle: 0..255

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);          // Explicit 12-bit ADC (0..4095)
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
  Serial.println("ESP32 Exp 05: Potentiometer LED Dimmer ready.");
}

void loop() {
  int adcValue = analogRead(POT_PIN);                 // 0..4095
  int duty = map(adcValue, 0, 4095, 0, 255);          // 0..255
  ledcWrite(LED_PIN, duty);                           // Update PWM duty

  float voltage = (adcValue / 4095.0f) * 3.3f;
  Serial.printf("ADC: %4d | Voltage: %.2f V | PWM Duty: %3d/255 (%3d%%)\n",
                adcValue, voltage, duty, (duty * 100) / 255);
  delay(150);
}
