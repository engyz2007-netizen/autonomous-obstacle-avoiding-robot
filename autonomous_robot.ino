
/*
  Project: Autonomous Obstacle Avoiding Robot
  Board: Arduino Uno
  Motor Driver: L293D
  Sensors: 3 Ultrasonic PING)))
  Motors: 2 DC Motors
*/

// Ultrasonic Sensors
const int frontSensor = 7;
const int rightSensor = 10;
const int leftSensor  = 11;

// Motor 1
const int enable1 = 5;
const int motor1A = 4;
const int motor1B = 3;

// Motor 2
const int enable2 = 6;
const int motor2A = 2;
const int motor2B = 8;

// Settings
const int forwardSpeed = 180;
const int reverseSpeed = 160;
const int turnSpeed = 200;

const int obstacleDistance = 20;

const int reverseTime = 350;
const int turnTime = 650;
const int turnAroundTime = 1300;

// Read ultrasonic sensor
int readDistance(int pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  delayMicroseconds(2);
  digitalWrite(pin, HIGH);
  delayMicroseconds(5);
  digitalWrite(pin, LOW);

  pinMode(pin, INPUT);

  long duration = pulseIn(pin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration / 29 / 2;
}

// Motor control
void stopMotors() {
  analogWrite(enable1, 0);
  analogWrite(enable2, 0);
}

void moveForward() {
  digitalWrite(motor1A, HIGH);
  digitalWrite(motor1B, LOW);

  digitalWrite(motor2A, HIGH);
  digitalWrite(motor2B, LOW);

  analogWrite(enable1, forwardSpeed);
  analogWrite(enable2, forwardSpeed);
}

void moveBackward() {
  digitalWrite(motor1A, LOW);
  digitalWrite(motor1B, HIGH);

  digitalWrite(motor2A, LOW);
  digitalWrite(motor2B, HIGH);

  analogWrite(enable1, reverseSpeed);
  analogWrite(enable2, reverseSpeed);
}

void turnRight() {
  digitalWrite(motor1A, HIGH);
  digitalWrite(motor1B, LOW);

  digitalWrite(motor2A, LOW);
  digitalWrite(motor2B, HIGH);

  analogWrite(enable1, turnSpeed);
  analogWrite(enable2, turnSpeed);
}

void turnLeft() {
  digitalWrite(motor1A, LOW);
  digitalWrite(motor1B, HIGH);

  digitalWrite(motor2A, HIGH);
  digitalWrite(motor2B, LOW);

  analogWrite(enable1, turnSpeed);
  analogWrite(enable2, turnSpeed);
}

// Setup
void setup() {
  Serial.begin(9600);

  pinMode(enable1, OUTPUT);
  pinMode(motor1A, OUTPUT);
  pinMode(motor1B, OUTPUT);

  pinMode(enable2, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(motor2B, OUTPUT);

  stopMotors();
}

// Main loop
void loop() {

  int frontDistance = readDistance(frontSensor);

  Serial.print("Front: ");
  Serial.println(frontDistance);

  if (frontDistance > obstacleDistance) {
    moveForward();
    delay(100);
    return;
  }

  stopMotors();
  delay(200);

  moveBackward();
  delay(reverseTime);

  stopMotors();
  delay(200);

  int rightDistance = readDistance(rightSensor);
  int leftDistance  = readDistance(leftSensor);

  Serial.print("Right: ");
  Serial.print(rightDistance);
  Serial.print(" | Left: ");
  Serial.println(leftDistance);

  if (rightDistance <= obstacleDistance &&
      leftDistance <= obstacleDistance) {

    Serial.println("BOTH SIDES BLOCKED");
    Serial.println("TURNING AROUND");

    moveBackward();
    delay(reverseTime);

    turnRight();
    delay(turnAroundTime);
  }

  else if (rightDistance > leftDistance) {

    Serial.println("CHOOSE RIGHT");

    turnRight();
    delay(turnTime);
  }

  else {

    Serial.println("CHOOSE LEFT");

    turnLeft();
    delay(turnTime);
  }

  stopMotors();
  delay(200);

  int newFrontDistance = readDistance(frontSensor);

  Serial.print("New Front: ");
  Serial.println(newFrontDistance);

  if (newFrontDistance > obstacleDistance) {
    moveForward();
    delay(400);
    stopMotors();
  }

  delay(100);
}
