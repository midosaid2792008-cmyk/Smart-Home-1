#include <Servo.h>

// ========== PIN CONFIGURATION ==========
const int waterSensorPin = A0;
const int touchSensorPin = 2;
const int servoPin = 9;
const int buzzerPin = 8;

// ========== SENSOR SETTINGS ==========
const int waterThreshold = 400;

// ========== SERVO SETTINGS ==========
const int OPEN_ANGLE = 90;
const int CLOSED_ANGLE = 0;

// ========== OBJECTS ==========
Servo myServo;

// ========== VARIABLES ==========
bool servoOpen = false;
bool lastTouchState = LOW;

void setup() {

  Serial.begin(9600);

  pinMode(touchSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(CLOSED_ANGLE);

  noTone(buzzerPin);

  Serial.println("SMART WATER AND TOUCH SYSTEM");
  Serial.println("============================");
}

void loop() {

  // Read Sensors
  int waterValue = analogRead(waterSensorPin);
  int touchState = digitalRead(touchSensorPin);

  // ========== WATER SENSOR ==========

  if (waterValue > waterThreshold) {

    // Open Servo Automatically
    if (!servoOpen) {

      myServo.write(OPEN_ANGLE);
      servoOpen = true;

      Serial.println("WATER DETECTED!");
      Serial.println("SERVO OPENED");
    }

    // Activate Buzzer
    tone(buzzerPin, 1000);

  }
  else {

    // Stop Buzzer
    noTone(buzzerPin);

  }

  // ========== TOUCH SENSOR ==========

  if (touchState == HIGH && lastTouchState == LOW) {

    delay(50);

    if (digitalRead(touchSensorPin) == HIGH) {

      servoOpen = !servoOpen;

      if (servoOpen) {

        myServo.write(OPEN_ANGLE);
        Serial.println("TOUCH: SERVO OPENED");

      }
      else {

        myServo.write(CLOSED_ANGLE);
        Serial.println("TOUCH: SERVO CLOSED");

      }
    }
  }

  lastTouchState = touchState;

  // ========== SERIAL MONITOR ==========

  Serial.print("Water Value: ");
  Serial.print(waterValue);

  Serial.print(" | Servo: ");

  if (servoOpen) {
    Serial.print("OPEN");
  }
  else {
    Serial.print("CLOSED");
  }

  Serial.print(" | Buzzer: ");

  if (waterValue > waterThreshold) {
    Serial.println("ON");
  }
  else {
    Serial.println("OFF");
  }

  delay(20);
}