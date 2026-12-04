// Smart Temperature Monitoring and Alert System
// Arduino Uno + LM35 Sensor + 16x2 I2C LCD + Buzzer

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize 16x2 LCD at I2C address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int TEMP_SENSOR_PIN = A0;  // LM35 Vout connected to A0
const int BUZZER_PIN      = 8;   // Piezo buzzer pin
const int RED_LED_PIN     = 9;   // Over-temperature alert LED
const int GREEN_LED_PIN   = 10;  // Normal status LED

// Threshold Configuration (with 1.0°C hysteresis to prevent buzzer chatter)
const float TEMP_THRESHOLD_HIGH = 35.0; // Trigger alert above 35.0°C
const float TEMP_THRESHOLD_LOW  = 34.0; // Clear alert once cooled below 34.0°C

bool alertActive = false;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Temp Monitor Sys");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear();
}

float readTemperatureCelsius() {
  // Average 10 samples to eliminate ADC noise
  long adcSum = 0;
  for (int i = 0; i < 10; i++) {
    adcSum += analogRead(TEMP_SENSOR_PIN);
    delay(10);
  }
  float avgAdc = adcSum / 10.0;

  // Convert ADC value (0-1023) to millivolts (0-5000 mV), then divide by 10 mV/°C
  float voltageMv = (avgAdc * 5000.0) / 1024.0;
  return voltageMv / 10.0;
}

void loop() {
  float tempC = readTemperatureCelsius();
  float tempF = (tempC * 9.0 / 5.0) + 32.0;

  // Evaluate Threshold with Hysteresis
  if (!alertActive && tempC >= TEMP_THRESHOLD_HIGH) {
    alertActive = true;
  } else if (alertActive && tempC <= TEMP_THRESHOLD_LOW) {
    alertActive = false;
  }

  // Update LCD Row 0: Live Temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempC, 1);
  lcd.print((char)223); // Degree symbol (°)
  lcd.print("C ");
  lcd.print(tempF, 0);
  lcd.print("F  ");

  // Update LCD Row 1, LEDs & Buzzer based on Alert State
  lcd.setCursor(0, 1);
  if (alertActive) {
    lcd.print("ALERT! HIGH TEMP");
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);

    // Intermittent alarm beep (1000 Hz tone)
    tone(BUZZER_PIN, 1000);
    delay(250);
    noTone(BUZZER_PIN);
    delay(250);
  } else {
    lcd.print("Status: NORMAL  ");
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
    noTone(BUZZER_PIN);
    delay(500);
  }

  // Serial Monitor Output for Logging
  Serial.print("Temperature: ");
  Serial.print(tempC, 2);
  Serial.print(" C | Threshold: ");
  Serial.print(TEMP_THRESHOLD_HIGH, 1);
  Serial.print(" C | State: ");
  Serial.println(alertActive ? "ALERT" : "NORMAL");
}
