// Motor pins
const int IN1 = 8;
const int IN2 = 9;
const int ENA = 10;

// Ultrasonic sensor pins
const int trigPin = 6;
const int echoPin = 7;

// Distance threshold in cm
const int distanceThreshold = 20;

// PWM values
const int motorStartPWM    = 200;
const int motorRunPWM      = 150;
const int motorReversePWM  = 150;
const int motorMinPWM      = 0;
const int pwmStep          = 10;
const int pwmDelay         = 30;

// Timing
const int reverseTime = 700; // ms

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // ensure motor is fully off on power-up
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

void loop() {
  long distance = getDistanceCM();
  Serial.print("Dist(cm): ");
  Serial.println(distance);

  if (distance > 0 && distance < distanceThreshold) {
    reverseMotor();
  } else {
    forwardMotor();
  }

  delay(100);
}

long getDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return -1;
  return duration * 0.034 / 2;
}

void forwardMotor() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // stall‑boost at PWM 200
  analogWrite(ENA, motorStartPWM);
  delay(200);

  // ramp down to run speed 150
  for (int p = motorStartPWM; p >= motorRunPWM; p -= pwmStep) {
    analogWrite(ENA, p);
    delay(pwmDelay);
  }
}

void reverseMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // stall‑boost reverse at PWM 200
  analogWrite(ENA, motorStartPWM);
  delay(200);

  // ramp down to reverse run speed 150
  for (int p = motorStartPWM; p >= motorReversePWM; p -= pwmStep) {
    analogWrite(ENA, p);
    delay(pwmDelay);
  }

  delay(reverseTime);  // keep reversing

  // ramp down to stop
  for (int p = motorReversePWM; p >= motorMinPWM; p -= pwmStep) {
    analogWrite(ENA, p);
    delay(pwmDelay);
  }

  // ensure full stop
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}



