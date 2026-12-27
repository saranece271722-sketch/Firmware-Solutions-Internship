/*
 * Experiment 06: Traffic Light Controller — Non-Blocking FSM (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completion needs confirmation (Reference Implementation)
 *
 * Hardware Connections:
 *   GPIO 25 -> 220 Ohm -> Red LED    (STOP, 5 s)
 *   GPIO 26 -> 220 Ohm -> Yellow LED (WAIT, 2 s)
 *   GPIO 27 -> 220 Ohm -> Green LED  (GO,   5 s)
 *   GND     -> Common Cathode Bus
 */

const uint8_t RED_PIN = 25;
const uint8_t YELLOW_PIN = 26;
const uint8_t GREEN_PIN = 27;

const unsigned long GREEN_MS  = 5000;
const unsigned long YELLOW_MS = 2000;
const unsigned long RED_MS    = 5000;

enum TrafficState { STATE_GREEN, STATE_YELLOW, STATE_RED };
TrafficState currentState = STATE_GREEN;
unsigned long stateStartMs = 0;

void applyState(TrafficState state) {
  digitalWrite(RED_PIN,    state == STATE_RED    ? HIGH : LOW);
  digitalWrite(YELLOW_PIN, state == STATE_YELLOW ? HIGH : LOW);
  digitalWrite(GREEN_PIN,  state == STATE_GREEN  ? HIGH : LOW);

  if (state == STATE_GREEN)  Serial.println("Signal: GREEN  (GO)   - 5 s");
  if (state == STATE_YELLOW) Serial.println("Signal: YELLOW (WAIT) - 2 s");
  if (state == STATE_RED)    Serial.println("Signal: RED    (STOP) - 5 s");
}

void setup() {
  Serial.begin(115200);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  stateStartMs = millis();
  applyState(currentState);
}

void loop() {
  unsigned long elapsed = millis() - stateStartMs;

  if (currentState == STATE_GREEN && elapsed >= GREEN_MS) {
    currentState = STATE_YELLOW;
    stateStartMs = millis();
    applyState(currentState);
  } else if (currentState == STATE_YELLOW && elapsed >= YELLOW_MS) {
    currentState = STATE_RED;
    stateStartMs = millis();
    applyState(currentState);
  } else if (currentState == STATE_RED && elapsed >= RED_MS) {
    currentState = STATE_GREEN;
    stateStartMs = millis();
    applyState(currentState);
  }
}
