#include <avr/sleep.h>
#include <avr/interrupt.h>

const int ledPin = 9;           // PWM pin for LED
const int motionPin = 2;        // Must be pin 2 (INT0), wakes up the arduino on motion
const int fadeInTime = 2000;
const int fadeOutTime = 3000;
const int motionTimeout = 5000;

volatile bool motionDetected = false;
bool ledOn = false;
unsigned long lastMotionTime = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(motionPin, INPUT);

  attachInterrupt(digitalPinToInterrupt(motionPin), motionISR, RISING); // Wake on motion
  analogWrite(ledPin, 0);  // LED off
}

void loop() {
  if (motionDetected) {
    motionDetected = false;
    lastMotionTime = millis();
    if (!ledOn) {
      fadeInLED();
      ledOn = true;
    }
  }

  // Check if timeout expired and no more motion
  if (ledOn && millis() - lastMotionTime > motionTimeout) {
    fadeOutLED();
    ledOn = false;
  }

  // If LED is off and no motion — enter sleep
  if (!ledOn) {
    enterSleep();
  }

  delay(50);  // Basic debounce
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

// Sleep mode without library
void enterSleep() {
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  noInterrupts(); // Disable interrupts to ensure atomic operation
  EIFR = bit(INTF0); // Clear INT0 flag
  interrupts(); // Re-enable interrupts
  sleep_cpu();  // Enter sleep — will wake on INT0
  sleep_disable(); // Resume normal operation
}

// Interrupt Service Routine for motion
void motionISR() {
  motionDetected = true;
}