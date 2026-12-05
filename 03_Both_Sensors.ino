
const int lowerTrig = 4;
const int lowerEcho = 5;

const int upperTrig = 2;
const int upperEcho = 3;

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

void setup() {
  Serial.begin(9600);

  pinMode(lowerTrig, OUTPUT);
  pinMode(lowerEcho, INPUT);

  pinMode(upperTrig, OUTPUT);
  pinMode(upperEcho, INPUT);

  Serial.println("SmartGuard - Both Sensors Test");
}

void loop() {

  float lowerDistance = readDistance(lowerTrig, lowerEcho);

  delay(60);

  float upperDistance = readDistance(upperTrig, upperEcho);

  Serial.println("----------------------");

  if (lowerDistance == -1) {
    Serial.println("Lower Sensor: No Echo");
  } else {
    Serial.print("Lower Distance: ");
    Serial.print(lowerDistance);
    Serial.println(" cm");
  }

  if (upperDistance == -1) {
    Serial.println("Upper Sensor: No Echo");
  } else {
    Serial.print("Upper Distance: ");
    Serial.print(upperDistance);
    Serial.println(" cm");
  }

  delay(200);
}
