/*
 * Experiment 09: 16x2 I2C LCD Interfacing (ESP32-WROOM-32)
 * Author: Saran S | II Year ECE | Sri Shakthi Institute of Engineering and Technology
 * Internship: Firmware Solutions (Coimbatore)
 * Status: Completed and verified (Observed output: "HI HELLO")
 *
 * Hardware Connections:
 *   5V (VIN) -> LCD VCC
 *   GND      -> LCD GND
 *   GPIO 21  -> LCD SDA
 *   GPIO 22  -> LCD SCL
 *
 * Required Library:
 *   LiquidCrystal I2C (by Frank de Brabander) via Arduino Library Manager
 *   Note: 0x27 is assumed; run an I2C Scanner if display stays blank (try 0x3F).
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t I2C_SDA_PIN = 21;
const uint8_t I2C_SCL_PIN = 22;
const uint8_t LCD_ADDR    = 0x27;    // Assumed address (common alternatives: 0x3F)

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  // Quick check to confirm an I2C device acknowledges LCD_ADDR
  Wire.beginTransmission(LCD_ADDR);
  byte error = Wire.endTransmission();
  if (error != 0) {
    Serial.printf("WARNING: No I2C device found at 0x%02X (error %d). Try 0x3F.\n",
                  LCD_ADDR, error);
  } else {
    Serial.printf("I2C LCD detected at address 0x%02X.\n", LCD_ADDR);
  }

  lcd.init();                        // Initialize 16x2 LCD controller
  lcd.backlight();                   // Turn ON LED backlight
  lcd.clear();

  lcd.setCursor(0, 0);               // Column 0, Row 0
  lcd.print("HI HELLO");             // Verified internship display message

  lcd.setCursor(0, 1);               // Column 0, Row 1
  lcd.print("ESP32 I2C Ready");
}

void loop() {
  // Static display; nothing needs to repeat in loop()
}
