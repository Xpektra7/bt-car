#include "BluetoothSerial.h"
#include <ESP32Servo.h> // MUST use this specific library for ESP32

BluetoothSerial SerialBT;
Servo myServo;

// Motor A (Left)
const int IN1 = 26;
const int IN2 = 27;
// Motor B (Right)
const int IN3 = 14;
const int IN4 = 12;

// Ultrasonic Sensor
const int trigPin = 5;
const int echoPin = 18;

// Servo Pin
const int servoPin = 13;

// Safety Threshold
const int obstacleDistance = 15; // cm

// Current State
String voiceCommand = "";
bool isMoving = false;

void setup() {
  Serial.begin(115200);
  
  // Initialize Bluetooth
  SerialBT.begin("ESP32_Voice_Car");
  Serial.println("Bluetooth Started. Ready to pair.");

  // Initialize Motor Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Initialize Sensor Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize Servo
  // Standard micro servos need pulse widths between 500 and 2400 microseconds
  myServo.setPeriodHertz(50);    
  myServo.attach(servoPin, 500, 2400); 
  myServo.write(90); // Set sensor to look straight ahead initially
  delay(500);
}

void loop() {
  int distanceForward = getDistance();
  
  // 1. Check for Obstacles First (Safety Override)
  if (distanceForward > 0 && distanceForward <= obstacleDistance) {
    stopMotors();
    Serial.println("Obstacle detected! Scanning area...");
    
    // Execute scanning routine
    int distanceRight = lookRight();
    int distanceLeft = lookLeft();
    
    // Evaluate and maneuver
    if (distanceLeft > distanceRight && distanceLeft > obstacleDistance) {
      Serial.println("Path clear to the Left. Turning...");
      turnLeft();
      delay(300); // Turn for half a second
      stopMotors();
    } 
    else if (distanceRight > distanceLeft && distanceRight > obstacleDistance) {
      Serial.println("Path clear to the Right. Turning...");
      turnRight();
      delay(300); // Turn for half a second
      stopMotors();
    } 
    else {
      // Both sides are blocked
      Serial.println("Trapped! Reversing...");
      moveBackward();
      delay(300); // Back up for half a second
      stopMotors();
    }
    
    // Reset to forward-looking after maneuvering
    // myServo.write(90);
    // delay(300);
  } 
  // 2. Process Bluetooth Voice Commands if path is clear
  else {
    if (SerialBT.available()) {
      voiceCommand = SerialBT.readString();
      voiceCommand.trim();
      voiceCommand.toLowerCase();
      
      Serial.println("Received command: " + voiceCommand);

      if (voiceCommand == "forward") {
        moveForward();
      } 
      else if (voiceCommand == "backward") {
        moveBackward();
      } 
      else if (voiceCommand == "left") {
        turnLeft();
        delay(300); // Turn briefly, then stop to await next command
        stopMotors();
      } 
      else if (voiceCommand == "right") {
        turnRight();
        delay(300); // Turn briefly, then stop to await next command
        stopMotors();
      } 
      else if (voiceCommand == "stop") {
        stopMotors();
      }
    }
  }
  
  delay(50);
}

// --- Scanning Functions ---

int lookRight() {
  myServo.write(10); // Look right
  delay(500);        // Wait for servo to reach position
  int distance = getDistance();
  delay(100);
  myServo.write(90); // Reset to center
  return distance;
}

int lookLeft() {
  myServo.write(170); // Look left
  delay(500);         // Wait for servo to reach position
  int distance = getDistance();
  delay(100);
  myServo.write(90);  // Reset to center
  return distance;
}

// --- Motor Control Functions ---

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  isMoving = true;
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  isMoving = true;
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  isMoving = true;
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  isMoving = true;
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  isMoving = false;
}

// --- Sensor Function ---

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); 
  
  if (duration == 0) return 999; 
  
  int distanceCm = duration * 0.034 / 2;
  return distanceCm;
}