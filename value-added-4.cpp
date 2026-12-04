// Automatic Street-Light Controller with Dynamic LDR Calibration & Hysteresis

const int LDR_PIN     = A0;
const int LED_PINS[]  = {9, 10, 11}; // PWM-capable pins for 3 street lights
const int NUM_LEDS    = 3;
const int CAL_BTN_PIN = 2;           // Optional push-button to recalibrate

// Dynamic calibration variables
int ambientBaseline = 700;
int nightOnThreshold  = 350;  // Turn LEDs ON when LDR drops below this
int dayOffThreshold   = 430;  // Turn LEDs OFF when LDR rises above this (Hysteresis = 80)

bool streetLightsOn = false;

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
  pinMode(CAL_BTN_PIN, INPUT_PULLUP);

  Serial.begin(9600);
  calibrateLDR(); // Automatically calibrate thresholds to current environment
}

// Reads 10 samples and averages them to filter 50Hz/60Hz indoor fluorescent flicker
int getFilteredLDR() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(LDR_PIN);
    delay(5);
  }
  return sum / 10;
}

// Auto-calibrates thresholds based on current daytime ambient light
void calibrateLDR() {
  Serial.println("\n[CALIBRATING] Keep sensor uncovered in normal ambient light...");
  
  // Blink LEDs twice to indicate calibration in progress
  for (int b = 0; b < 2; b++) {
    setBrightness(150);
    delay(150);
    setBrightness(0);
    delay(150);
  }

  long total = 0;
  for (int i = 0; i < 20; i++) {
    total += getFilteredLDR();
    delay(25);
  }
  ambientBaseline = total / 20;

  // Set Night ON threshold at 55% of daytime baseline, Day OFF at 68%
  nightOnThreshold = constrain((int)(ambientBaseline * 0.55), 80, 850);
  dayOffThreshold  = constrain((int)(ambientBaseline * 0.68), nightOnThreshold + 50, 920);

  Serial.print("Baseline Ambient ADC: "); Serial.println(ambientBaseline);
  Serial.print("Auto Night-ON Threshold (<): "); Serial.println(nightOnThreshold);
  Serial.print("Auto Day-OFF Threshold (>): "); Serial.println(dayOffThreshold);
  Serial.println("--------------------------------------------------");
}

void setBrightness(int pwmValue) {
  for (int i = 0; i < NUM_LEDS; i++) {
    analogWrite(LED_PINS[i], pwmValue);
  }
}

void loop() {
  // Re-calibrate if button on Pin 2 is pressed
  if (digitalRead(CAL_BTN_PIN) == LOW) {
    calibrateLDR();
  }

  int currentLight = getFilteredLDR();

  // Hysteresis Switching Logic
  if (!streetLightsOn && currentLight < nightOnThreshold) {
    streetLightsOn = true;
    setBrightness(255); // Full brightness ON
  } 
  else if (streetLightsOn && currentLight > dayOffThreshold) {
    streetLightsOn = false;
    setBrightness(0);   // OFF
  }

  // Diagnostic Serial Telemetry
  Serial.print("ADC: ");
  Serial.print(currentLight);
  Serial.print(" | Range [ON < ");
  Serial.print(nightOnThreshold);
  Serial.print(", OFF > ");
  Serial.print(dayOffThreshold);
  Serial.print("] | State: ");
  Serial.println(streetLightsOn ? "ON (Night)" : "OFF (Day)");

  delay(300);
}
