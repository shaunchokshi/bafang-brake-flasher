// ATtiny85 Brake Light Flasher Code

// --- Pin Definitions ---
// Note: On ATtiny85, A1 is the same as physical pin 7, which is digital pin 2 (PB2).
// We use the Arduino analog pin naming convention for clarity with analogRead().
const int SENSE_PIN = A1;  // Physical Pin 7 (PB2) for voltage sensing
const int MOSFET_PIN = 0;  // Physical Pin 5 (PB0) to drive the MOSFET gate

// --- Configuration ---
// The ADC gives a 0-1023 value for 0-5V.
// Calculated values: 38V -> 2.92V -> ADC reading of ~598
//                     57V -> 4.38V -> ADC reading of ~897
// We set the threshold safely in between.
const int BRAKE_THRESHOLD_ADC = 750; // ADC value corresponding to ~46V

// Flashing rate: 120 bpm = 2 Hz.
// Period = 1 / 2 Hz = 500 ms.
// On for 250ms, off for 250ms.
const int FLASH_INTERVAL_MS = 200;

// --- State Variables ---
unsigned long previousMillis = 0;
int lampState = LOW;

void setup() {
  // Set the MOSFET pin as an output
  pinMode(MOSFET_PIN, OUTPUT);
  
  // Set the initial state to running lamp (steady ON)
  digitalWrite(MOSFET_PIN, HIGH); // HIGH turns the N-Channel MOSFET ON
}

void loop() {
  // 1. Read the input voltage from the voltage divider
  int sensorValue = analogRead(SENSE_PIN);

  // 2. Check if the brake is applied
  if (sensorValue > BRAKE_THRESHOLD_ADC) {
    // --- BRAKE MODE: Flash the lamp ---
    unsigned long currentMillis = millis();

    // Check if it's time to toggle the lamp state
    if (currentMillis - previousMillis >= FLASH_INTERVAL_MS) {
      // Save the last time we blinked
      previousMillis = currentMillis;

      // If the lamp is off, turn it on and vice-versa
      if (lampState == LOW) {
        lampState = HIGH;
      } else {
        lampState = LOW;
      }

      // Set the MOSFET to the new lampState
      digitalWrite(MOSFET_PIN, lampState);
    }
  } else {
    // --- RUNNING MODE: Keep the lamp steady ON ---
    // Ensure the lamp is on and reset any flashing state
    digitalWrite(MOSFET_PIN, HIGH);
    lampState = HIGH; // Keep state consistent for the next brake event
  }
}
