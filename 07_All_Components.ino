
const int lowerTrig = 4;
const int lowerEcho = 5;

const int upperTrig = 2;
const int upperEcho = 3;

const int lowerBuzzer = 6;
const int upperBuzzer = 7;

const int gasSensor = A0;
const int gasBuzzer = 8;

const int GAS_THRESHOLD = 350;
const int GAS_RELEASE = 320;

const int MAX_DISTANCE = 30;

bool gasDetected = false;
bool gasBuzzerState = false;

unsigned long gasPreviousTime = 0;

// Obstacle alarm state
int alarmPhase = 0;
unsigned long alarmPreviousTime = 0;
int activeBuzzer = -1;
bool obstacleToneOn = false;


// Read ultrasonic sensor
float readDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}


// Stop obstacle buzzers
void stopObstacleBuzzers() {

  noTone(lowerBuzzer);
  noTone(upperBuzzer);

  obstacleToneOn = false;
  activeBuzzer = -1;
  alarmPhase = 0;
}


// Update obstacle alarm
void updateObstacleAlarm(float distance, int buzzerPin,
                         bool isUpper) {

  if (distance < 0 || distance > MAX_DISTANCE) {
    stopObstacleBuzzers();
    return;
  }

  unsigned long currentTime = millis();

  // Very close obstacle: continuous alarm
  if (distance < 5) {

    if (activeBuzzer != buzzerPin || !obstacleToneOn) {
      stopObstacleBuzzers();

      tone(buzzerPin, 2000);

      activeBuzzer = buzzerPin;
      obstacleToneOn = true;
    }

    return;
  }

  // Change active buzzer if needed
  if (activeBuzzer != buzzerPin) {
    stopObstacleBuzzers();
    activeBuzzer = buzzerPin;
    alarmPreviousTime = currentTime;
  }

  // Alarm speed according to distance
  unsigned long pauseTime =
      (distance > 15) ? 600UL : 250UL;

  unsigned long duration;

  if (isUpper) {

    // Upper: two short beeps
    if (alarmPhase == 0 || alarmPhase == 2) {
      duration = 100;
    } else if (alarmPhase == 1) {
      duration = 100;
    } else {
      duration = pauseTime;
    }

  } else {

    // Lower: one beep
    if (alarmPhase == 0) {
      duration = 150;
    } else {
      duration = pauseTime;
    }
  }

  if (currentTime - alarmPreviousTime >= duration) {

    alarmPreviousTime = currentTime;

    if (isUpper) {

      alarmPhase++;

      if (alarmPhase > 3) {
        alarmPhase = 0;
      }

      if (alarmPhase == 0 || alarmPhase == 2) {
        tone(buzzerPin, 2000);
        obstacleToneOn = true;
      } else {
        noTone(buzzerPin);
        obstacleToneOn = false;
      }

    } else {

      alarmPhase++;

      if (alarmPhase > 1) {
        alarmPhase = 0;
      }

      if (alarmPhase == 0) {
        tone(buzzerPin, 2000);
        obstacleToneOn = true;
      } else {
        noTone(buzzerPin);
        obstacleToneOn = false;
      }
    }
  }
}


void setup() {

  Serial.begin(9600);

  pinMode(lowerTrig, OUTPUT);
  pinMode(lowerEcho, INPUT);

  pinMode(upperTrig, OUTPUT);
  pinMode(upperEcho, INPUT);

  pinMode(lowerBuzzer, OUTPUT);
  pinMode(upperBuzzer, OUTPUT);

  pinMode(gasBuzzer, OUTPUT);

  digitalWrite(gasBuzzer, LOW);

  Serial.println("SmartGuard - All Components Test");
}


void loop() {

  // Read both ultrasonic sensors
  float lowerDistance = readDistance(lowerTrig, lowerEcho);

  delay(60);

  float upperDistance = readDistance(upperTrig, upperEcho);

  // Read gas sensor
  int gasValue = analogRead(gasSensor);

  Serial.println("------------------------");

  if (lowerDistance < 0) {
    Serial.println("Lower: No Echo");
  } else {
    Serial.print("Lower Distance: ");
    Serial.print(lowerDistance);
    Serial.println(" cm");
  }

  if (upperDistance < 0) {
    Serial.println("Upper: No Echo");
  } else {
    Serial.print("Upper Distance: ");
    Serial.print(upperDistance);
    Serial.println(" cm");
  }

  Serial.print("Gas Value: ");
  Serial.println(gasValue);


  // Gas detection with hysteresis
  if (!gasDetected && gasValue >= GAS_THRESHOLD) {

    gasDetected = true;
    Serial.println("GAS WARNING!");
  }

  if (gasDetected && gasValue <= GAS_RELEASE) {

    gasDetected = false;
    Serial.println("GAS NORMAL");
  }


  // Gas alarm has the highest priority
  if (gasDetected) {

    stopObstacleBuzzers();

    unsigned long currentTime = millis();

    if (currentTime - gasPreviousTime >=
        (gasBuzzerState ? 700UL : 300UL)) {

      gasBuzzerState = !gasBuzzerState;

      digitalWrite(gasBuzzer,
                   gasBuzzerState ? HIGH : LOW);

      gasPreviousTime = currentTime;
    }

    return;
  }


  // Gas alarm is off
  digitalWrite(gasBuzzer, LOW);
  gasBuzzerState = false;


  // Upper sensor has priority if both detect obstacles
  if (upperDistance > 0 && upperDistance <= MAX_DISTANCE) {

    updateObstacleAlarm(upperDistance, upperBuzzer, true);

  } else if (lowerDistance > 0 &&
             lowerDistance <= MAX_DISTANCE) {

    updateObstacleAlarm(lowerDistance, lowerBuzzer, false);

  } else {

    stopObstacleBuzzers();
  }
}
