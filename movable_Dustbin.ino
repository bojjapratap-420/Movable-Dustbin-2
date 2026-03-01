#include <Servo.h>
#include <SoftwareSerial.h>

// ---------------- Bluetooth ----------------
SoftwareSerial bluetooth(2, 3);   // RX, TX

// ---------------- Motor Driver ----------------
int IN1 = 4;
int IN2 = 5;
int IN3 = 6;
int IN4 = 7;

// ---------------- Ultrasonic Sensor ----------------
int trigPin = 8;
int echoPin = 9;

// ---------------- Servo (Dustbin Lid) ----------------
Servo lidServo;
int servoPin = 10;

// ---------------- IR Sensor (Dustbin Full) ----------------
int irPin = 11;

// ---------------- Variables ----------------
long duration;
int distance;
char command;

void setup() {

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // IR sensor
  pinMode(irPin, INPUT);

  // Servo
  lidServo.attach(servoPin);
  lidServo.write(0);     // lid closed

  // Bluetooth + Serial
  bluetooth.begin(9600);
  Serial.begin(9600);
  Serial.println("Smart Movable Dustbin Started");
}

void loop() {

  // ---------- Bluetooth Control ----------
  if (bluetooth.available()) {
    command = bluetooth.read();

    if (command == 'F') forward();
    else if (command == 'B') backward();
    else if (command == 'L') left();
    else if (command == 'R') right();
    else if (command == 'S') stopMotor();
  }

  // ---------- Ultrasonic Distance ----------
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // Check IR sensor (dustbin full)
  int irStatus = digitalRead(irPin);

  // If hand near & bin is not full → open lid
  if (distance <= 15 && irStatus == LOW) {
    lidServo.write(90);
    delay(2000);
    lidServo.write(0);
  }

  delay(200);
}

// ---------- Motor Functions ----------
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}