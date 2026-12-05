
const int trigPin = 2;
const int echoPin = 3;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("Upper Sensor Test Started");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    Serial.println("No Echo");
  } else {
    float distance = duration * 0.0343 / 2;

    Serial.print("Upper Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(300);
}
