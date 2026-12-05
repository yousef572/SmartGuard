
const int gasSensor = A0;
const int gasBuzzer = 8;

const int GAS_THRESHOLD = 350;
const int GAS_RELEASE = 320;

bool gasDetected = false;

unsigned long previousTime = 0;
bool buzzerState = false;

void setup() {
  Serial.begin(9600);

  pinMode(gasBuzzer, OUTPUT);
  digitalWrite(gasBuzzer, LOW);

  Serial.println("SmartGuard - Gas Sensor Test");
}

void loop() {

  int gasValue = analogRead(gasSensor);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  // Detect gas level
  if (!gasDetected && gasValue >= GAS_THRESHOLD) {
    gasDetected = true;
    Serial.println("GAS WARNING!");
  }

  // Return to normal
  if (gasDetected && gasValue <= GAS_RELEASE) {
    gasDetected = false;
    Serial.println("GAS NORMAL");
  }

  // Buzzer control
  if (gasDetected) {

    unsigned long currentTime = millis();

    if (currentTime - previousTime >=
        (buzzerState ? 700UL : 300UL)) {

      buzzerState = !buzzerState;

      digitalWrite(gasBuzzer,
                   buzzerState ? HIGH : LOW);

      previousTime = currentTime;
    }

  } else {

    digitalWrite(gasBuzzer, LOW);
    buzzerState = false;
  }

  delay(200);
}
