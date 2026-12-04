// Smart Street Light System using Arduino Uno & LDR

const int LDR_PIN = A0;          // Analog pin connected to LDR voltage divider
const int STREET_LIGHT_1 = 9;    // Street light LED 1
const int STREET_LIGHT_2 = 10;   // Street light LED 2
const int STREET_LIGHT_3 = 11;   // Street light LED 3

// Calibration Thresholds (0 = Pitch Dark, 1023 = Bright Light)
const int DARK_THRESHOLD  = 350; // Turn lights ON when reading drops below 350
const int LIGHT_THRESHOLD = 420; // Turn lights OFF when reading rises above 420

bool lightsState = false;        // Tracks current ON/OFF state

void setup() {
  pinMode(STREET_LIGHT_1, OUTPUT);
  pinMode(STREET_LIGHT_2, OUTPUT);
  pinMode(STREET_LIGHT_3, OUTPUT);

  Serial.begin(9600);
  Serial.println("=== Smart Street Light System Initialized ===");
}

void loop() {
  // Take average of 5 readings to filter electrical noise
  int total = 0;
  for (int i = 0; i < 5; i++) {
    total += analogRead(LDR_PIN);
    delay(10);
  }
  int ldrValue = total / 5;

  // Hysteresis control logic
  if (!lightsState && ldrValue < DARK_THRESHOLD) {
    lightsState = true;
    setStreetLights(HIGH);
  } 
  else if (lightsState && ldrValue > LIGHT_THRESHOLD) {
    lightsState = false;
    setStreetLights(LOW);
  }

  // Print live telemetry to Serial Monitor for calibration
  Serial.print("LDR Reading: ");
  Serial.print(ldrValue);
  Serial.print(" | Street Lights: ");
  Serial.println(lightsState ? "ON (Night Mode)" : "OFF (Day Mode)");

  delay(500);
}

void setStreetLights(int state) {
  digitalWrite(STREET_LIGHT_1, state);
  digitalWrite(STREET_LIGHT_2, state);
  digitalWrite(STREET_LIGHT_3, state);
}
