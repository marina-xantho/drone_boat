#include <Wire.h>
#include <Adafruit_AS5600.h>

// ---- Pins ----
const int IN1 = 12;               // motor input 1
const int IN2 = 11;               // motor input 2
const int BUTTON_PIN = 2;         // button to GND (uses internal pull-up)

// ---- Settings ----
const unsigned long RUN_MS = 3000;       // motor run time after each press
const unsigned long PRINT_EVERY_MS = 250; // angle print interval

// ---- State ----
bool nextForward = true;
unsigned long lastPrint = 0;

// ---- Sensor ----
Adafruit_AS5600 as5600;           // I2C addr 0x36

// ---------- helpers ----------
bool buttonPressed() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(25);
    if (digitalRead(BUTTON_PIN) == LOW) {
      while (digitalRead(BUTTON_PIN) == LOW) {} // wait release
      delay(25);
      return true;
    }
  }
  return false;
}

void forward() { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); }
void reverse() { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); }
// Coast stop (gentler on supply than hard brake)
void stopMotor(){ digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW); }

// Convert raw 0..4095 to degrees 0..360
static inline float rawToDeg(uint16_t raw) {
  return (raw * 360.0f) / 4096.0f;
}

// Smallest signed delta between two raw angles, in degrees (-180..+180)
float deltaDeg(uint16_t fromRaw, uint16_t toRaw) {
  int16_t d = (int16_t)(( (toRaw - fromRaw + 2048) & 0x0FFF) - 2048);
  return d * 360.0f / 4096.0f;
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  stopMotor();

  Serial.begin(9600);
  // For ESP32 custom pins: Wire.begin(SDA_PIN, SCL_PIN);
  Wire.begin();
  // Optional: faster I2C, if your board supports it
  // Wire.setClock(400000);

  if (!as5600.begin()) {
    Serial.println("AS5600 NOT FOUND (0x36). Check SDA/SCL/VIN/GND wiring.");
  } else {
    Serial.println("AS5600 detected at 0x36. Streaming angle...");
  }
  Serial.println("Ready: Press button to run motor; each press toggles direction.");
}

void loop() {
  // --- Periodic angle print ---
  if (millis() - lastPrint >= PRINT_EVERY_MS) {
    lastPrint = millis();

    uint16_t raw = as5600.getAngle();  // 0..4095
    float deg = rawToDeg(raw);

    Serial.print("Angle: ");
    Serial.print(deg, 1);
    Serial.println(" deg");
  }

  // --- Button press: run motor then report degrees moved ---
  if (buttonPressed()) {
    uint16_t startRaw = as5600.getAngle();

    if (nextForward) {
      forward();
      Serial.println("MOTOR: FORWARD...");
    } else {
      reverse();
      Serial.println("MOTOR: REVERSE...");
    }

    unsigned long t0 = millis();
    while (millis() - t0 < RUN_MS) {
      // (optional) you could still print angle here, but we'll keep it quiet
      // to reduce serial spam while running
      delay(5);
    }

    stopMotor();
    Serial.println("MOTOR: Stopped.");

    uint16_t movedDeg = as5600.getAngle();
    float endRaw= deltaDeg(startRaw, endRaw);

    Serial.print("Moved by ~");
    Serial.print(movedDeg, 1);
    Serial.println(" deg");

    nextForward = !nextForward;
  }
}