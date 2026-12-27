/*
 * Experiment 10: ESP32 Digital Dice — Version 1.0
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completed and verified (LCD output confirmed during internship;
 *         exact wiring and code below are a validated reference implementation)
 *
 * Hardware Connections:
 *   5V (VIN) -> LCD VCC | GND -> LCD GND
 *   GPIO 21  -> LCD SDA | GPIO 22 -> LCD SCL (Addr 0x27 assumed)
 *   GPIO 18  -> SW1 (Roll Button) -> GND (INPUT_PULLUP)
 *   GPIO 25  -> 220 Ohm (R1) -> LED1 (Green) -> GND
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t I2C_SDA_PIN = 21;
const uint8_t I2C_SCL_PIN = 22;
const uint8_t LCD_ADDR    = 0x27;    // Assumed; try 0x3F if blank
const uint8_t ROLL_BTN    = 18;      // Active-LOW roll trigger
const uint8_t LED_PIN     = 25;      // Visual roll indicator

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

const unsigned long DEBOUNCE_MS = 50;
int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastDebounceTime = 0;

void rollDice() {
  Serial.println("Rolling dice...");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Rolling...    ");

  // Short visual roll animation
  for (int i = 0; i < 6; i++) {
    int animVal = (esp_random() % 6) + 1;
    digitalWrite(LED_PIN, i % 2 == 0 ? HIGH : LOW);
    lcd.setCursor(6, 1);
    lcd.printf("[ %d ]", animVal);
    delay(120);
  }

  // Final hardware-random result (1 to 6)
  int result = (esp_random() % 6) + 1;
  digitalWrite(LED_PIN, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DIGITAL DICE v1");
  lcd.setCursor(0, 1);
  lcd.printf("Result: [ %d ]", result);
  Serial.printf("Dice Result: %d\n", result);

  delay(200);
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(ROLL_BTN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DIGITAL DICE v1");
  lcd.setCursor(0, 1);
  lcd.print("Press to Roll!");
  Serial.println("ESP32 Exp 10: Digital Dice v1.0 ready.");
}

void loop() {
  int reading = digitalRead(ROLL_BTN);
  if (reading != lastReading) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) >= DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        rollDice();
      }
    }
  }
  lastReading = reading;
}
