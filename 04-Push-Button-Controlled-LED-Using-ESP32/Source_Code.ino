/*
 * Experiment 04: Push Button Controlled LED with Debouncing (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   GPIO 18 -> Push Button (SW1) -> GND   (Uses internal INPUT_PULLUP)
 *   GPIO 25 -> 220 Ohm (R1) -> LED1 (+) -> GND
 */

const uint8_t BUTTON_PIN = 18;           // Input pin with internal pull-up
const uint8_t LED_PIN = 25;              // Output pin for LED
const unsigned long DEBOUNCE_MS = 50;    // Software debounce threshold

bool ledState = LOW;                     // Current toggled LED state
int lastReading = HIGH;                  // Previous raw pin sample
int stableState = HIGH;                  // Last debounced button state
unsigned long lastDebounceTime = 0;      // Timestamp of last raw change

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);     // Unpressed = HIGH, Pressed = LOW
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, ledState);
  Serial.println("ESP32 Exp 04: Push Button LED Toggle ready.");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();         // Reset timer on any bounce edge
  }

  if ((millis() - lastDebounceTime) >= DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {          // Falling edge: button pressed
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);
        Serial.print("Button pressed -> LED is now: ");
        Serial.println(ledState ? "ON" : "OFF");
      }
    }
  }
  lastReading = reading;
}
