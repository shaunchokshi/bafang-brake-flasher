# ATtiny85-Based Voltage-Sensing Brake Light Flasher

## 1. Overview

This project is a custom-designed microcontroller-based circuit that enhances a vehicle's rear lighting system. It intelligently distinguishes between two voltage levels on a single circuit: a lower voltage for the standard "running light" mode and a higher voltage for the "brake light" mode.

Upon detecting the higher brake voltage, the module overrides the standard steady-on light and introduces a flashing (pulsing) effect at approximately 120 BPM (2 Hz). This flashing significantly increases the visibility and conspicuousness of the braking action, improving safety. When the brake is released and the voltage returns to the lower running light level, the module reverts to a standard steady-on output.

The final design is highly efficient, robust, and built with a minimal number of common through-hole components, making it easy to assemble and integrate.

## 2. Features

- **Automatic Voltage Sensing:** No separate signal wire from the brake sensor is required. The module monitors the lamp's own power line.
- **Distinct Brake Indication:** Provides a 120 BPM flashing signal during braking for improved safety and awareness.
- **Solid-State Reliability:** Utilizes a powerful logic-level MOSFET for silent, efficient, and reliable switching of the lamp load.
- **Low Power Consumption:** The control circuit runs on a highly efficient buck converter, drawing minimal power.
- **Compact & Robust Design:** Built around the ATtiny85 microcontroller, the circuit has a small footprint and a low component count, leading to high reliability.
- **Wide Operating Voltage:** Designed to function flawlessly with input voltages ranging from ~36VDC to 58VDC.

## 3. Technical Specifications

| Parameter                  | Value                                        |
| :------------------------- | :------------------------------------------- |
| **Operating Voltage**      |                                              |
| - Running Light Mode       | ~38 VDC (Nominal)                            |
| - Brake Light Mode         | ~57 VDC (Nominal)                            |
| **Maximum Voltage**        | 60 VDC (limited by MOSFET)                   |
| **Load Characteristics**   |                                              |
| - Typical Power            | 1-2 Watts                                    |
| - Maximum Supported Load   | >10A (limited by MOSFET, practically by traces) |
| **Control Circuit**        |                                              |
| - Microcontroller          | ATtiny85                                     |
| - Logic Voltage            | 5 VDC                                        |
| **Brake Flasher**          |                                              |
| - Flash Rate               | 120 BPM / 2 Hz                               |
| - Duty Cycle               | 50%                                          |

## 4. Circuit Design

The final design is an elegant and simple circuit that consists of three main blocks:

1.  **Power Supply:** A high-voltage buck converter module steps down the incoming 38-58V line voltage to a clean, stable 5V rail to power the ATtiny85 microcontroller.

2.  **Voltage Sensing:** A resistive voltage divider (R1=120kΩ, R2=10kΩ) scales down the high input voltage to a range (0-5V) that the ATtiny85's Analog-to-Digital Converter (ADC) can safely read. The ADC reading allows the firmware to determine whether the system is in running or braking mode.

3.  **Load Switching:** An **RFP30N06LE**, which is a powerful logic-level N-Channel MOSFET, is used as a low-side switch to control the lamp. The ATtiny85's output pin directly drives the MOSFET's gate. Because the RFP30N06LE is a logic-level device, the 5V signal from the microcontroller is sufficient to turn it fully on, enabling highly efficient switching without the need for a complex gate driver circuit. A 10kΩ pull-down resistor on the gate ensures the MOSFET remains reliably off when not being actively driven.

This minimalist design ensures high reliability and ease of assembly.

## 5. Bill of Materials (BOM)

| Ref. | Qty | Value / Part             | Description                       |
| :--- | :-: | :----------------------- | :-------------------------------- |
| U1   | 1   | ATtiny85 (DIP-8)         | The microcontroller.              |
| M1   | 1   | Buck Converter (100V-in) | 38-58V IN -> **5V OUT**.          |
| C1   | 1   | 10µF Capacitor           | Decoupling for the ATtiny85.      |
| R1   | 1   | 120 kΩ Resistor (1/4W)   | Top of the voltage divider.       |
| R2   | 1   | 10 kΩ Resistor (1/4W)    | Bottom of the voltage divider.    |
| Q1   | 1   | **RFP30N06LE** MOSFET    | The logic-level load switch.      |
| R_PD | 1   | 10 kΩ Resistor (1/4W)    | Gate pull-down resistor.          |
| J1-J4| 4   | Screw Terminals          | For external connections.         |

## 6. Firmware

The device is controlled by a small program running on the ATtiny85, written in C++ using the Arduino framework. The logic is straightforward:

1.  **`setup()`**: The MOSFET control pin is initialized as an output and set HIGH to turn the lamp on for the default running light state.
2.  **`loop()`**: 
    - The analog voltage is continuously read from the voltage divider via the `SENSE_PIN`.
    - This value is compared against a pre-defined `BRAKE_THRESHOLD_ADC`.
    - If the value is **below** the threshold, the MOSFET is kept HIGH, holding the lamp in a steady "on" state.
    - If the value is **above** the threshold, the program enters a non-blocking timing loop using `millis()` to toggle the MOSFET's state every 250ms, creating the 2 Hz flashing effect.

```cpp
// ATtiny85 Brake Light Flasher Code

const int SENSE_PIN = A1;  // Physical Pin 7 (PB2) for voltage sensing
const int MOSFET_PIN = 0;  // Physical Pin 5 (PB0) to drive the MOSFET gate

const int BRAKE_THRESHOLD_ADC = 750; // ADC value corresponding to ~46V
const int FLASH_INTERVAL_MS = 250;   // 250ms on, 250ms off -> 2 Hz

unsigned long previousMillis = 0;
int lampState = LOW;

void setup() {
  pinMode(MOSFET_PIN, OUTPUT);
  digitalWrite(MOSFET_PIN, HIGH); // Default to steady ON
}

void loop() {
  int sensorValue = analogRead(SENSE_PIN);

  if (sensorValue > BRAKE_THRESHOLD_ADC) {
    // BRAKE MODE: Flash the lamp
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= FLASH_INTERVAL_MS) {
      previousMillis = currentMillis;
      lampState = !lampState; // Toggle state
      digitalWrite(MOSFET_PIN, lampState);
    }
  } else {
    // RUNNING MODE: Keep the lamp steady ON
    digitalWrite(MOSFET_PIN, HIGH);
    lampState = HIGH; // Reset state for next brake event
  }
}
```

## 7. Installation

1.  **Disconnect Power:** Ensure the vehicle's battery is disconnected before installation.
2.  **Connections:** Wire the module using the screw terminals as follows:
    - **VIN+**: Connect to the positive wire running to the lamp.
    - **GND**: Connect to the vehicle's chassis ground.
    - **LAMP+**: This is an output. Connect it to the positive terminal of the lamp itself.
    - **LAMP-**: This is an output. Connect it to the negative terminal of the lamp.
3.  **Verify Operation:** Reconnect the battery. The running light should illuminate steadily. Apply the brakes; the light should begin to flash. Release the brakes; the light should return to a steady illumination.

