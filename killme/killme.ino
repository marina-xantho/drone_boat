#include <Wire.h>
#include <Adafruit_AS5600.h>

// Pins
const int IN1 = 12;
const int IN2 = 11;
const int BUTTON_PIN = 2;

// Constsants
const unsigned long RUN_MS = 3000;
const unsigned long PRINT_EVERY_MS = 250;

// State variables
bool nextForward = true;
unsigned long lastPrint = 0;

// Initialize sensors
Adafruit_AS5600 as5600;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // HIGH when idle, LOW when pressed
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  stopMotor();
  Serial.begin(9600);

  // Initialize encoder via analog pins
  Wire.begin(A4, A5);
}

void loop() {
  // Print the angle every PRINT_EVERY_MS
  if (millis() - lastPrint >= PRINT_EVERY_MS) {
    lastPrint = millis();
    uint16_t raw = as5600.getAngle();
    float deg = (raw * 360.0f) / 4096.0f;
    Serial.print("Angle: ");
    Serial.print(deg, 1);
    Serial.println(" deg");
  }

  // Button press runs motor for RUN_MS, toggling direction each time
  if (buttonPressed()) {
    if (nextForward) {
      forward();
    } else {
      reverse();
    }
    delay(RUN_MS);
    stopMotor();
    nextForward = !nextForward;
  }
}

// Detect if button was pressed
bool buttonPressed() {
  // Detect a press (LOW)
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(25);
    if (digitalRead(BUTTON_PIN) == LOW) {
      // Wait until the button is released so one press counts once
      while (digitalRead(BUTTON_PIN) == LOW) {}
      delay(25);
      return true;
    }
  }
  return false;
}

// Forward code
void forward() {
  // Adjust HIGH/LOW if your motor spins the "wrong" way
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

// Backwards code
void reverse() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

// Disengage motor
void stopMotor() {
  // Set both to high for braking and stopping the motor from spinning
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
}