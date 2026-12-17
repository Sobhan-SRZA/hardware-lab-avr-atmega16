# 03 – Wireless Temperature Monitoring (LM35 + LCD + RF 433 MHz)

Wireless temperature transmission system using **LM35** sensor, **RF 433 MHz** modules, and **16×2 LCD** display based on the **ATmega16** microcontroller.

This project consists of two separate parts:
- **Transmitter**: Reads temperature from LM35 and sends it wirelessly
- **Receiver**: Receives the temperature data and displays it on the LCD

---

## 📋 Table of Contents

- [03 – Wireless Temperature Monitoring (LM35 + LCD + RF 433 MHz)](#03--wireless-temperature-monitoring-lm35--lcd--rf-433-mhz)
  - [📋 Table of Contents](#-table-of-contents)
  - [📖 Overview](#-overview)
  - [✨ Features](#-features)
  - [🛠 Hardware Requirements](#-hardware-requirements)
    - [Transmitter Side](#transmitter-side)
    - [Receiver Side](#receiver-side)
  - [📌 Pin Configuration](#-pin-configuration)
    - [Transmitter](#transmitter)
    - [Receiver](#receiver)
    - [UART Settings (Both Sides)](#uart-settings-both-sides)
  - [💻 Software Requirements](#-software-requirements)
  - [⚙️ How It Works](#️-how-it-works)
    - [Transmitter](#transmitter-1)
    - [Receiver](#receiver-1)
  - [📦 Proteus Library Installation](#-proteus-library-installation)
    - [Installation Steps:](#installation-steps)
  - [🔌 Circuit Diagram](#-circuit-diagram)
  - [🚀 How to Use](#-how-to-use)
    - [1. Simulation (Proteus 8)](#1-simulation-proteus-8)
    - [2. Real Hardware](#2-real-hardware)
  - [📁 Project Structure](#-project-structure)
  - [🎥 Demo](#-demo)
  - [📝 Notes](#-notes)
  - [📄 Related Files](#-related-files)

---

## 📖 Overview

The transmitter unit measures temperature using the LM35 sensor and sends the value via a **RF 433 MHz Transmitter** module.  
The receiver unit receives the data through a **RF 433 MHz Receiver** and displays the temperature on a 16×2 LCD.

- **Microcontroller:** ATmega16 (both sides)
- **Sensor:** LM35
- **Display:** 16×2 LCD
- **Wireless Module:** RF 433 MHz (ASK)
- **Communication:** UART (9600 bps)
- **Compiler:** CodeVisionAVR
- **Simulation:** Proteus 8

---

## ✨ Features

- Real-time wireless temperature transmission
- Separate Transmitter and Receiver firmwares
- Temperature displayed in **Celsius (°C)**
- Simple UART-based protocol
- Includes both **Wireless** and **Wired** Proteus simulations
- Update rate: approximately every 1 second

---

## 🛠 Hardware Requirements

### Transmitter Side

| Component              | Quantity | Description                 |
| ---------------------- | -------- | --------------------------- |
| ATmega16               | 1        | Microcontroller             |
| LM35                   | 1        | Analog temperature sensor   |
| RF 433 MHz Transmitter | 1        | Wireless transmitter module |
| Power Supply 5V        | 1        | Regulated                   |

### Receiver Side

| Component           | Quantity | Description              |
| ------------------- | -------- | ------------------------ |
| ATmega16            | 1        | Microcontroller          |
| RF 433 MHz Receiver | 1        | Wireless receiver module |
| 16×2 LCD            | 1        | Character LCD            |
| 10kΩ Potentiometer  | 1        | LCD contrast             |
| Power Supply 5V     | 1        | Regulated                |

---

## 📌 Pin Configuration

### Transmitter

| Peripheral         | ATmega16 Pin | Description              |
| ------------------ | ------------ | ------------------------ |
| LM35 Output        | PA0 (ADC0)   | Analog temperature input |
| RF 433 MHz TX Data | TXD (PD1)    | UART Transmit            |

### Receiver

| Peripheral         | ATmega16 Pin | Description                 |
| ------------------ | ------------ | --------------------------- |
| RF 433 MHz RX Data | RXD (PD0)    | UART Receive                |
| LCD                | PORTC        | Data + Control (via `alcd`) |

### UART Settings (Both Sides)
- Baud Rate: **9600**
- UBRR value (8 MHz): **0x33 (51)**
- Data Bits: 8
- Stop Bits: 1
- Parity: None

---

## 💻 Software Requirements

| Tool          | Version / Notes              |
| ------------- | ---------------------------- |
| CodeVisionAVR | Recommended                  |
| Proteus       | **Version 8**                |
| Programmer    | USBasp / AVRDUDESS / ProgISP |

---

## ⚙️ How It Works

### Transmitter
1. Reads the analog voltage from LM35 using ADC0.
2. Converts the ADC value to temperature:
   ```c
   Temperature = (ADC_Value × 500) / 1024
   ```
3. Sends the temperature as a string followed by `\r` via UART (connected to RF 433 TX module).

### Receiver
1. Receives characters via UART (from RF 433 RX module).
2. Buffers the incoming data until `\r` or `\n` is received.
3. Converts the received string to an integer.
4. Displays the temperature on the LCD.

---

## 📦 Proteus Library Installation

This project requires the **RF 433 MHz Module** library for Proteus.

### Installation Steps:

1. Download the library from:
   ```
   docs/RF433 Module Library.zip
   ```

2. Extract the ZIP file.

3. Copy the library files into your Proteus library directory:

   **Typical path:**
   ```
   C:\Program Files (x86)\Labcenter Electronics\Proteus 8 Professional\LIBRARY
   ```

4. Restart Proteus completely.

5. Search for **RF433**, **433MHz**, or **ASK** modules in the component list.

---

## 🔌 Circuit Diagram

Two simulation files are provided:

| File                            | Description                            |
| ------------------------------- | -------------------------------------- |
| `proteus/lm35-lcd-rf433.pdsprj` | Full wireless version (RF 433 MHz)     |
| `proteus/lm35-lcd-wire.pdsprj`  | Wired version (for testing without RF) |

Open them with **Proteus 8** after installing the library.

---

## 🚀 How to Use

### 1. Simulation (Proteus 8)

1. Install the RF433 library (see above).
2. Open the desired `.pdsprj` file.
3. Load the hex files:
   - Transmitter → `firmware/transmitter.hex`
   - Receiver → `firmware/reciver.hex`
4. Run the simulation.

### 2. Real Hardware

1. Compile both `transmitter.c` and `reciver.c` in CodeVisionAVR.
2. Program two separate ATmega16 microcontrollers.
3. Connect the hardware according to the pin configuration.
4. Power both sides.
5. The receiver LCD should display the temperature received from the transmitter.

---

## 📁 Project Structure

```
03-lm35-lcd-rf433/
├── firmware/
│   ├── transmitter.c        # Transmitter source code
│   ├── transmitter.hex
│   ├── reciver.c            # Receiver source code
│   └── reciver.hex
├── proteus/
│   ├── lm35-lcd-rf433.pdsprj   # Wireless simulation
│   └── lm35-lcd-wire.pdsprj    # Wired simulation
├── docs/
│   ├── RF433 Module Library.zip
│   ├── demo1.png
│   ├── demo2.png
│   └── گزارش کار آزمایشگاه سخت افزار - انتقال بی سیم دما.pdf
└── README.md
```

---

## 🎥 Demo

![Demo 1](./docs/demo1.png)

![Demo 2](./docs/demo2.png)

> You can replace or add more images/videos here.

---

## 📝 Notes

- The receiver source file is named `reciver.c` (typo of “receiver”).
- RF 433 MHz modules are simple ASK modules and do not have built-in addressing. Interference may occur if multiple transmitters are nearby.
- For better range and reliability, consider using modules with antenna.
- Make sure both sides use the **same baud rate** (9600).
- In the wired simulation version, the UART lines are connected directly (useful for debugging).

---

## 📄 Related Files

- Lab Report (PDF): [`docs/گزارش کار آزمایشگاه سخت افزار - انتقال بی سیم دما.pdf`](./docs/گزارش%20کار%20آزمایشگاه%20سخت%20افزار%20-%20انتقال%20بی%20سیم%20دما.pdf)
- Proteus Library: [`docs/RF433 Module Library.zip`](./docs/RF433%20Module%20Library.zip)

---

**Author:** Sobhan Rasoulzadeh Asl  
**Part of:** [hardware-lab-avr-atmega16](https://github.com/Sobhan-SRZA/hardware-lab-avr-atmega16)