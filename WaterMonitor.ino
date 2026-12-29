// HC-SR04 Pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// LEDs
#define redLED 19
#define yellowLED 21
#define greenLED 23

// Buzzer
#define buzzer 22

float distance;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buzzer, OUTPUT);
}

void loop() {

  // Trigger ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  long duration = pulseIn(ECHO_PIN, HIGH);

  // Calculate distance in cm
  distance = duration * 0.0343 / 2.0;

  Serial.print("Distance = ");
  Serial.print(distance);
  Serial.println(" cm");

  // RED LEVEL (17 - 21 cm)
  if (distance >= 17 && distance <= 21) {

    digitalWrite(redLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);

    noTone(buzzer);
  }

  // YELLOW LEVEL (11 - 16 cm)
  else if (distance >= 11 && distance <= 16) {

    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(greenLED, LOW);

    noTone(buzzer);
  }

  // GREEN LEVEL (7 - 10 cm) + BUZZER
  else if (distance >= 7 && distance <= 10) {

    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);

    // Fast buzzer
    tone(buzzer, 2000);
    delay(100);

    noTone(buzzer);
    delay(100);
  }

  // Outside the specified ranges
  else {

    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);

    noTone(buzzer);
  }

  delay(200);
}