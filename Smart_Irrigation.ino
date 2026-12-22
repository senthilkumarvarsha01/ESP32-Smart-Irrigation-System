/*
  ESP32-Based Smart Irrigation System
  Soil sensor AO: GPIO 34 | Relay IN: GPIO 25

  Calibrate DRY_VALUE and WET_VALUE for your sensor and soil.
  Confirm whether your relay is active-LOW or active-HIGH.
  Never power the pump from an ESP32 GPIO or 3.3V pin.
*/
const int SOIL_SENSOR_PIN = 34;
const int RELAY_PIN = 25;

// EXAMPLE values only: replace after measuring dry and wet soil.
const int DRY_VALUE = 3000;
const int WET_VALUE = 1200;

// Set true for active-LOW relay modules; otherwise set false.
const bool RELAY_ACTIVE_LOW = true;

// Example moisture thresholds; adjust after calibration.
const int START_WATERING_PERCENT = 35;
const int STOP_WATERING_PERCENT = 55;

const unsigned long READ_INTERVAL_MS = 2000;
unsigned long lastReadTime = 0;
bool pumpIsOn = false;

void setPump(bool turnOn) {
  pumpIsOn = turnOn;
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, turnOn ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, turnOn ? HIGH : LOW);
  }
}

int readMoisturePercent(int rawValue) {
  int percent = map(rawValue, DRY_VALUE, WET_VALUE, 0, 100);
  return constrain(percent, 0, 100);
}

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);  // Keep pump OFF at startup.
  Serial.println("ESP32 Smart Irrigation System");
}

void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = now;

    int rawValue = analogRead(SOIL_SENSOR_PIN);
    int moisture = readMoisturePercent(rawValue);

    Serial.print("Raw sensor value: ");
    Serial.print(rawValue);
    Serial.print(" | Estimated moisture: ");
    Serial.print(moisture);
    Serial.println("%");

    // Hysteresis prevents rapid relay switching near one threshold.
    if (!pumpIsOn && moisture < START_WATERING_PERCENT) {
      setPump(true);
      Serial.println("Soil is dry: pump ON");
    } else if (pumpIsOn && moisture >= STOP_WATERING_PERCENT) {
      setPump(false);
      Serial.println("Moisture target reached: pump OFF");
    }

    Serial.print("Pump status: ");
    Serial.println(pumpIsOn ? "ON" : "OFF");
    Serial.println("------------------------------");
  }
}
