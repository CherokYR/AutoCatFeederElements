#include <Wire.h>
#include <RTClib.h>
#include <Servo.h>

RTC_DS1307 rtc;
Servo myServo;

const int buttonPin = 7;

bool morningDone = false;
bool eveningDone = false;

void rotateServo() {
  myServo.write(15);   // Move to 15°
  delay(2000);         // Stay 2 seconds
  myServo.write(0);    // Return to 0°
}

void setup() {
  Serial.begin(9600);
  myServo.attach(6);
  pinMode(buttonPin, INPUT_PULLUP);

  if (!rtc.begin()) {
    Serial.println("RTC not found!");
    while (1);
  }



  myServo.write(0);
}

void loop() {
  DateTime now = rtc.now();
Serial.print("Time: ");

if (now.hour() < 10) Serial.print("0");
Serial.print(now.hour());

Serial.print(":");

if (now.minute() < 10) Serial.print("0");
Serial.print(now.minute());

Serial.println();

  // ---- MORNING 06:00 ----
  if (now.hour() == 7 && now.minute() == 30 && !morningDone) {
    rotateServo();
    morningDone = true;
  }

  // ---- EVENING 18:00 ----
  if (now.hour() == 18 && now.minute() == 0 && !eveningDone) {
    rotateServo();
    eveningDone = true;
  }

  // Reset flags after minute passes
  if (now.minute() == 1) {
    morningDone = false;
    eveningDone = false;
  }

  //Button Press
  if (digitalRead(buttonPin) == LOW) {
    Serial.println("Button Pressed!");
    rotateServo();
    delay(100);  // 
  }

  delay(50);
}