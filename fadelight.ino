#include <LowPower.h>

const int ledPin = 9;           // PWM pin for LED
const int motionPin = 2;        // Digital input from PIR motion sensor
const int fadeInTime = 2000;    // 2 seconds fade in
const int fadeOutTime = 3000;   // 3 seconds fade out
const int motionTimeout = 5000; // Time to wait before starting fade out (ms)

bool ledOn = false;
unsigned long lastMotionTime = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(motionPin, INPUT);
  analogWrite(ledPin, 0);  // LED off
}

void loop() {
  if (digitalRead(motionPin) == HIGH) {
    lastMotionTime = millis();
    if (!ledOn) {
      fadeInLED();
      ledOn = true;
    }
  }

  if (ledOn && millis() - lastMotionTime > motionTimeout) {
    fadeOutLED();
    ledOn = false;
    enterLowPower();
  }

  delay(50);  // Short delay to debounce sensor input
}

void fadeInLED() {
  for (int i = 0; i <= 255; i++) {
    analogWrite(ledPin, i);
    delay(fadeInTime / 255);
  }
}

void fadeOutLED() {
  for (int i = 255; i >= 0; i--) {
    analogWrite(ledPin, i);
    delay(fadeOutTime / 255);
  }
  analogWrite(ledPin, 0);
}

void enterLowPower() {
  // Sleep for 8s chunks until motion is detected
  while (digitalRead(motionPin) == LOW) {
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
}