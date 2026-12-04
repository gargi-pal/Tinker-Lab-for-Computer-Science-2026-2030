// Automatic Plant Irrigation System using Arduino, Soil Moisture Sensor & Relay

const int SENSOR_POWER_PIN = 7;  // Powers sensor only during measurement
const int SENSOR_ANALOG_PIN = A0;
const int RELAY_PIN = 8;         // Connected to Relay IN
const int PUMP_LED_PIN = 12;     // Red LED: Pump ON
const int OK_LED_PIN = 13;       // Green LED: Moisture OK

// Most 5V relay modules are Active-LOW (LOW = Relay ON, HIGH = Relay OFF)
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// Calibration Values (Higher value = Drier soil; calibrate for your soil type)
const int DRY_THRESHOLD = 700;   // Start watering when reading > 700
const int WET_THRESHOLD = 450;   // Stop watering when reading < 450

// Safety Limit: Maximum continuous watering duration (10 seconds)
const unsigned long MAX_PUMP_TIME_MS = 10000;
unsigned long pumpStartTime = 0;
bool isWatering = false;

void setup() {
  pinMode(SENSOR_POWER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(PUMP_LED_PIN, OUTPUT);
  pinMode(OK_LED_PIN, OUTPUT);

  // Ensure relay and sensor start in OFF state
  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(SENSOR_POWER_PIN, LOW);

  Serial.begin(9600);
  Serial.println("=== Automatic Plant Irrigation System Ready ===");
}

int readSoilMoisture() {
  digitalWrite(SENSOR_POWER_PIN, HIGH); // Energize sensor
  delay(50);                            // Allow voltage to stabilize
  
  long sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += analogRead(SENSOR_ANALOG_PIN);
    delay(10);
  }
  
  digitalWrite(SENSOR_POWER_PIN, LOW);  // De-energize sensor to prevent corrosion
  return sum / 5;
}

void loop() {
  int moistureRaw = readSoilMoisture();
  // Map raw value (1023=0% dry, 300=100% wet) to readable percentage
  int moisturePercent = constrain(map(moistureRaw, 1023, 300, 0, 100), 0, 100);

  // Control logic with hysteresis and timeout safety
  if (!isWatering && moistureRaw > DRY_THRESHOLD) {
    isWatering = true;
    pumpStartTime = millis();
    digitalWrite(RELAY_PIN, RELAY_ON);
    digitalWrite(PUMP_LED_PIN, HIGH);
    digitalWrite(OK_LED_PIN, LOW);
    Serial.println("[ACTION] Soil dry -> Pump STARTED");
  } 
  else if (isWatering) {
    bool soilWetEnough = (moistureRaw < WET_THRESHOLD);
    bool timeoutReached = (millis() - pumpStartTime >= MAX_PUMP_TIME_MS);

    if (soilWetEnough || timeoutReached) {
      isWatering = false;
      digitalWrite(RELAY_PIN, RELAY_OFF);
      digitalWrite(PUMP_LED_PIN, LOW);
      digitalWrite(OK_LED_PIN, HIGH);
      
      if (timeoutReached && !soilWetEnough) {
        Serial.println("[SAFETY STOP] Max pump runtime reached! Check water reservoir or probe.");
      } else {
        Serial.println("[ACTION] Target moisture reached -> Pump STOPPED");
      }
    }
  } else {
    digitalWrite(PUMP_LED_PIN, LOW);
    digitalWrite(OK_LED_PIN, HIGH);
  }

  // Telemetry Log
  Serial.print("Raw Sensor: ");
  Serial.print(moistureRaw);
  Serial.print(" | Moisture: ");
  Serial.print(moisturePercent);
  Serial.print("% | Pump: ");
  Serial.println(isWatering ? "ON" : "OFF");

  delay(2000); // Sample every 2 seconds
}
