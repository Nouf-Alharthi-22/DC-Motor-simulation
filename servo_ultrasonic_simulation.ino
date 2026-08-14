#include <Servo.h>

Servo servo;

#define M1_EN 5
#define M1_IN1 2
#define M1_IN2 3

#define M2_EN 6
#define M2_IN1 4
#define M2_IN2 7

#define M3_EN 9
#define M3_IN1 8
#define M3_IN2 10

#define M4_EN 6
#define M4_IN1 11
#define M4_IN2 12

#define TRIG A0
#define ECHO A1

#define SERVO_PIN 13

void stopMotors() {
  analogWrite(M1_EN, 0);
  analogWrite(M2_EN, 0);
  analogWrite(M3_EN, 0);

  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, LOW);

  digitalWrite(M2_IN1, LOW);
  digitalWrite(M2_IN2, LOW);

  digitalWrite(M3_IN1, LOW);
  digitalWrite(M3_IN2, LOW);

  digitalWrite(M4_IN1, LOW);
  digitalWrite(M4_IN2, LOW);
}

void forward() {
  digitalWrite(M1_IN1, HIGH);
  digitalWrite(M1_IN2, LOW);

  digitalWrite(M2_IN1, HIGH);
  digitalWrite(M2_IN2, LOW);

  digitalWrite(M3_IN1, HIGH);
  digitalWrite(M3_IN2, LOW);

  digitalWrite(M4_IN1, HIGH);
  digitalWrite(M4_IN2, LOW);

  analogWrite(M1_EN, 255);
  analogWrite(M2_EN, 255);
  analogWrite(M3_EN, 255);
}

void backward() {
  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, HIGH);

  digitalWrite(M2_IN1, LOW);
  digitalWrite(M2_IN2, HIGH);

  digitalWrite(M3_IN1, LOW);
  digitalWrite(M3_IN2, HIGH);

  digitalWrite(M4_IN1, LOW);
  digitalWrite(M4_IN2, HIGH);

  analogWrite(M1_EN, 255);
  analogWrite(M2_EN, 255);
  analogWrite(M3_EN, 255);
}

void turnRight() {
  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, HIGH);

  digitalWrite(M2_IN1, LOW);
  digitalWrite(M2_IN2, HIGH);

  digitalWrite(M3_IN1, HIGH);
  digitalWrite(M3_IN2, LOW);

  digitalWrite(M4_IN1, HIGH);
  digitalWrite(M4_IN2, LOW);

  analogWrite(M1_EN, 255);
  analogWrite(M2_EN, 255);
  analogWrite(M3_EN, 255);
}

void turnLeft() {
  digitalWrite(M1_IN1, HIGH);
  digitalWrite(M1_IN2, LOW);

  digitalWrite(M2_IN1, HIGH);
  digitalWrite(M2_IN2, LOW);

  digitalWrite(M3_IN1, LOW);
  digitalWrite(M3_IN2, HIGH);

  digitalWrite(M4_IN1, LOW);
  digitalWrite(M4_IN2, HIGH);

  analogWrite(M1_EN, 255);
  analogWrite(M2_EN, 255);
  analogWrite(M3_EN, 255);
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.034 / 2;
}

void avoidObstacle() {
  stopMotors();
  delay(300);

  servo.write(30);
  delay(500);
  long rightDistance = getDistance();

  servo.write(150);
  delay(500);
  long leftDistance = getDistance();

  servo.write(90);
  delay(300);

  if (rightDistance > leftDistance) {
    turnRight();
    delay(1500);
  } else {
    turnLeft();
    delay(1500);
  }

  stopMotors();
}

void checkObstacle() {
  if (getDistance() <= 10) {
    avoidObstacle();
  }
}

void setup() {
  pinMode(M1_EN, OUTPUT);
  pinMode(M1_IN1, OUTPUT);
  pinMode(M1_IN2, OUTPUT);

  pinMode(M2_EN, OUTPUT);
  pinMode(M2_IN1, OUTPUT);
  pinMode(M2_IN2, OUTPUT);

  pinMode(M3_EN, OUTPUT);
  pinMode(M3_IN1, OUTPUT);
  pinMode(M3_IN2, OUTPUT);

  pinMode(M4_IN1, OUTPUT);
  pinMode(M4_IN2, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(90);

  stopMotors();
}

void loop() {

  unsigned long startTime = millis();

  while (millis() - startTime < 30000) {
    if (getDistance() <= 10) {
      avoidObstacle();
    } else {
      forward();
    }
    delay(50);
  }

  stopMotors();
  delay(500);

  startTime = millis();

  while (millis() - startTime < 60000) {
    if (getDistance() <= 10) {
      avoidObstacle();
    } else {
      backward();
    }
    delay(50);
  }

  stopMotors();
  delay(500);

  startTime = millis();

  while (millis() - startTime < 60000) {

    if (getDistance() <= 10) {
      avoidObstacle();
    } else {
      turnRight();
      delay(3000);
    }

    if (getDistance() <= 10) {
      avoidObstacle();
    } else {
      turnLeft();
      delay(3000);
    }
  }

  stopMotors();
  servo.write(90);

  delay(1000);
}