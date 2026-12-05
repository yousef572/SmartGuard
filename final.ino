
// ==========================================
// SMARTGUARD - Smart Blind Assistance Cane
// Arduino UNO R3
// ==========================================

// ---------- LOWER ULTRASONIC ----------
const int lowerTrig = 4;
const int lowerEcho = 5;
const int lowerBuzzer = 6;

// ---------- UPPER ULTRASONIC ----------
const int upperTrig = 2;
const int upperEcho = 3;
const int upperBuzzer = 7;

// ---------- MQ-2 GAS SENSOR ----------
const int gasSensor = A0;
const int gasBuzzer = 8;

// ---------- SETTINGS ----------
const float MAX_DISTANCE = 30.0;
const float VERY_CLOSE = 5.0;

// Experimental values based on current
// clean-air reading. NOT safety calibration.
const int GAS_THRESHOLD = 150;
const int GAS_RELEASE = 130;

// ---------- GAS FILTER ----------
float filteredGas = 0;
bool gasFilterStarted = false;
bool gasDetected = false;

unsigned long lastGasRead = 0;
unsigned long lastSerialPrint = 0;

const unsigned long GAS_READ_INTERVAL = 100;
const unsigned long SERIAL_INTERVAL = 500;

// ==========================================
// READ ULTRASONIC DISTANCE
// ==========================================
float readDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// ==========================================
// LOWER BUZZER PATTERN
// ==========================================
void lowerAlarm(float distance) {

  if (distance < 0 || distance > MAX_DISTANCE) {
    digitalWrite(lowerBuzzer, LOW);
    return;
  }

  if (distance <= VERY_CLOSE) {
    digitalWrite(lowerBuzzer, HIGH);
    return;
  }

  unsigned long currentTime = millis();

  unsigned long cycleTime;
  unsigned long onTime;

  if (distance <= 15) {
    cycleTime = 300;
    onTime = 100;
  } else {
    cycleTime = 600;
    onTime = 150;
  }

  unsigned long phase = currentTime % cycleTime;

  digitalWrite(
    lowerBuzzer,
    phase < onTime ? HIGH : LOW
  );
}

// ==========================================
// UPPER BUZZER PATTERN
// ==========================================
void upperAlarm(float distance) {

  if (distance < 0 || distance > MAX_DISTANCE) {
    digitalWrite(upperBuzzer, LOW);
    return;
  }

  unsigned long currentTime = millis();

  unsigned long cycleTime;

  if (distance <= 15) {
    cycleTime = 600;
  } else {
    cycleTime = 900;
  }

  unsigned long phase = currentTime % cycleTime;

  // Two short beeps in each cycle
  bool buzzerOn =
    (phase < 100) ||
    (phase >= 200 && phase < 300);

  digitalWrite(
    upperBuzzer,
    buzzerOn ? HIGH : LOW
  );
}

// ==========================================
// GAS BUZZER PATTERN
// ==========================================
void gasAlarm() {

  unsigned long phase = millis() % 1000;

  // 700 ms ON, 300 ms OFF
  digitalWrite(
    gasBuzzer,
    phase < 700 ? HIGH : LOW
  );
}

// ==========================================
// SETUP
// ==========================================
void setup() {

  Serial.begin(9600);

  pinMode(lowerTrig, OUTPUT);
  pinMode(lowerEcho, INPUT);

  pinMode(upperTrig, OUTPUT);
  pinMode(upperEcho, INPUT);

  pinMode(lowerBuzzer, OUTPUT);
  pinMode(upperBuzzer, OUTPUT);

  pinMode(gasSensor, INPUT);
  pinMode(gasBuzzer, OUTPUT);

  digitalWrite(lowerBuzzer, LOW);
  digitalWrite(upperBuzzer, LOW);
  digitalWrite(gasBuzzer, LOW);

  Serial.println("========================");
  Serial.println(" SMARTGUARD STARTED");
  Serial.println("========================");
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {

  unsigned long currentTime = millis();

  // ---------- READ GAS SENSOR ----------
  if (currentTime - lastGasRead >= GAS_READ_INTERVAL) {

    lastGasRead = currentTime;

    int rawGas = analogRead(gasSensor);

    if (!gasFilterStarted) {
      filteredGas = rawGas;
      gasFilterStarted = true;
    } else {
      // Moving average style smoothing
      filteredGas = (filteredGas * 0.8) + (rawGas * 0.2);
    }

    // Gas detection with hysteresis
    if (!gasDetected && filteredGas >= GAS_THRESHOLD) {
      gasDetected = true;
      Serial.println("GAS WARNING!");
    }

    if (gasDetected && filteredGas <= GAS_RELEASE) {
      gasDetected = false;
      Serial.println("GAS NORMAL");
    }
  }

  // ---------- READ ULTRASONIC SENSORS ----------
  float lowerDistance =
    readDistance(lowerTrig, lowerEcho);

  delay(60);

  float upperDistance =
    readDistance(upperTrig, upperEcho);

  // ---------- ALARM PRIORITY ----------
  if (gasDetected) {

    // Gas alarm has highest priority
    digitalWrite(lowerBuzzer, LOW);
    digitalWrite(upperBuzzer, LOW);

    gasAlarm();

  } else {

    digitalWrite(gasBuzzer, LOW);

    lowerAlarm(lowerDistance);
    upperAlarm(upperDistance);
  }

  // ---------- SERIAL MONITOR ----------
  if (currentTime - lastSerialPrint >= SERIAL_INTERVAL) {

    lastSerialPrint = currentTime;

    Serial.println("------------------------");

    Serial.print("Lower Distance: ");
    Serial.print(lowerDistance);
    Serial.println(" cm");

    Serial.print("Upper Distance: ");
    Serial.print(upperDistance);
    Serial.println(" cm");

    Serial.print("Gas Value: ");
    Serial.println(filteredGas);

    Serial.print("Gas Status: ");
    Serial.println(gasDetected ? "WARNING" : "NORMAL");
  }
}
