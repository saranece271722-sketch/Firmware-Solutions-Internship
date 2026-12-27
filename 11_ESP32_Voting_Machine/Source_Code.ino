/*
 * Experiment 11: ESP32 3-Candidate Voting Machine
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Planned / not verified (Reference Implementation)
 *
 * Hardware Connections:
 *   5V (VIN) -> LCD VCC | GND -> LCD GND
 *   GPIO 21  -> LCD SDA | GPIO 22 -> LCD SCL (Addr 0x27 assumed)
 *   GPIO 18  -> SW1 (Candidate A) -> GND (INPUT_PULLUP)
 *   GPIO 19  -> SW2 (Candidate B) -> GND (INPUT_PULLUP)
 *   GPIO 23  -> SW3 (Candidate C) -> GND (INPUT_PULLUP)
 *   GPIO 32  -> SW4 (Result/Reset) -> GND (Short: Result, Hold >=2s: Reset)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t I2C_SDA_PIN = 21;
const uint8_t I2C_SCL_PIN = 22;
const uint8_t LCD_ADDR    = 0x27;    // Assumed; try 0x3F if blank

const uint8_t BTN_A   = 18;
const uint8_t BTN_B   = 19;
const uint8_t BTN_C   = 23;
const uint8_t BTN_RES = 32;

const unsigned long DEBOUNCE_MS = 50;
const unsigned long RESET_HOLD_MS = 2000;

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

uint16_t votesA = 0, votesB = 0, votesC = 0;

struct DebouncedBtn {
  uint8_t pin;
  int lastReading;
  int stableState;
  unsigned long lastChangeMs;
};

DebouncedBtn btnA = {BTN_A, HIGH, HIGH, 0};
DebouncedBtn btnB = {BTN_B, HIGH, HIGH, 0};
DebouncedBtn btnC = {BTN_C, HIGH, HIGH, 0};

int resLastReading = HIGH;
int resStableState = HIGH;
unsigned long resLastChangeMs = 0;
unsigned long resPressStartMs = 0;

bool buttonPressed(DebouncedBtn &b) {
  int reading = digitalRead(b.pin);
  if (reading != b.lastReading) {
    b.lastChangeMs = millis();
  }
  bool triggered = false;
  if ((millis() - b.lastChangeMs) >= DEBOUNCE_MS) {
    if (reading != b.stableState) {
      b.stableState = reading;
      if (b.stableState == LOW) triggered = true;
    }
  }
  b.lastReading = reading;
  return triggered;
}

void showTally() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ESP32 VOTING");
  lcd.setCursor(0, 1);
  lcd.printf("A:%u B:%u C:%u", votesA, votesB, votesC);
}

void confirmVote(const char *candidate) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Vote Recorded:");
  lcd.setCursor(0, 1);
  lcd.print(candidate);
  Serial.printf("Vote cast for %s | Tally A:%u B:%u C:%u\n",
                candidate, votesA, votesB, votesC);
  delay(700);
  showTally();
}

void showResult() {
  lcd.clear();
  lcd.setCursor(0, 0);
  uint16_t maxVotes = max(votesA, max(votesB, votesC));
  if (maxVotes == 0) {
    lcd.print("No Votes Cast");
    lcd.setCursor(0, 1);
    lcd.print("Press A, B, or C");
  } else {
    int winners = (votesA == maxVotes) + (votesB == maxVotes) + (votesC == maxVotes);
    if (winners > 1) {
      lcd.print("RESULT: TIE!");
      lcd.setCursor(0, 1);
      lcd.printf("A:%u B:%u C:%u", votesA, votesB, votesC);
    } else if (votesA == maxVotes) {
      lcd.print("WINNER: Cand A");
      lcd.setCursor(0, 1);
      lcd.printf("Votes: %u", votesA);
    } else if (votesB == maxVotes) {
      lcd.print("WINNER: Cand B");
      lcd.setCursor(0, 1);
      lcd.printf("Votes: %u", votesB);
    } else {
      lcd.print("WINNER: Cand C");
      lcd.setCursor(0, 1);
      lcd.printf("Votes: %u", votesC);
    }
  }
  delay(3000);
  showTally();
}

void resetVotes() {
  votesA = votesB = votesC = 0;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Votes Cleared!");
  lcd.setCursor(0, 1);
  lcd.print("Ready to Vote");
  Serial.println("All vote counts reset to 0.");
  delay(1200);
  showTally();
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_A, INPUT_PULLUP);
  pinMode(BTN_B, INPUT_PULLUP);
  pinMode(BTN_C, INPUT_PULLUP);
  pinMode(BTN_RES, INPUT_PULLUP);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  lcd.init();
  lcd.backlight();
  showTally();
  Serial.println("ESP32 Exp 11: Voting Machine reference firmware ready.");
}

void loop() {
  if (buttonPressed(btnA)) { votesA++; confirmVote("Candidate A"); }
  if (buttonPressed(btnB)) { votesB++; confirmVote("Candidate B"); }
  if (buttonPressed(btnC)) { votesC++; confirmVote("Candidate C"); }

  // Handle SW4 Result (short press) vs Reset (long press >= 2 s)
  int rReading = digitalRead(BTN_RES);
  if (rReading != resLastReading) {
    resLastChangeMs = millis();
  }
  if ((millis() - resLastChangeMs) >= DEBOUNCE_MS) {
    if (rReading != resStableState) {
      resStableState = rReading;
      if (resStableState == LOW) {
        resPressStartMs = millis();
      } else {
        unsigned long held = millis() - resPressStartMs;
        if (held >= RESET_HOLD_MS) resetVotes();
        else showResult();
      }
    }
  }
  resLastReading = rReading;
}
