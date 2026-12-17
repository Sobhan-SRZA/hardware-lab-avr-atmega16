# 02 – HC-05 Bluetooth Module with ATmega16

Configuration and data communication with the **HC-05 Bluetooth module** using the **ATmega16** microcontroller via UART.

---

## 📋 Table of Contents

- [02 – HC-05 Bluetooth Module with ATmega16](#02--hc-05-bluetooth-module-with-atmega16)
  - [📋 Table of Contents](#-table-of-contents)
  - [📖 Overview](#-overview)
  - [✨ Features](#-features)
  - [🛠 Hardware Requirements](#-hardware-requirements)
  - [📌 Pin Configuration](#-pin-configuration)
    - [UART Settings](#uart-settings)
  - [💻 Software Requirements](#-software-requirements)
  - [⚙️ How It Works](#️-how-it-works)
  - [📡 AT Commands Used](#-at-commands-used)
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

This project demonstrates how to configure the HC-05 Bluetooth module using AT commands and then send data wirelessly from the ATmega16 to a smartphone or computer.

- **Microcontroller:** ATmega16
- **Module:** HC-05 Bluetooth
- **Communication:** UART (9600 bps)
- **Clock:** 8 MHz
- **Compiler:** CodeVisionAVR
- **Simulation:** Proteus 8

---

## ✨ Features

- Automatic entry into AT Command Mode
- Configuration of:
  - Device Name
  - Role (Slave)
  - Connection Mode
  - Password
  - UART Baud Rate
- Continuous data transmission after configuration
- Compatible with Android/iOS Bluetooth terminals

---

## 🛠 Hardware Requirements

| Component              | Quantity | Description                          |
| ---------------------- | -------- | ------------------------------------ |
| ATmega16               | 1        | Microcontroller                      |
| HC-05 Bluetooth Module | 1        | Bluetooth SPP module                 |
| 1kΩ / 2.2kΩ Resistors  | 2        | Voltage divider for RX (optional)    |
| Power Supply 5V        | 1        | Regulated (HC-05 works with 3.3V–5V) |
| Breadboard / PCB       | 1        | -                                    |

> **Note:** Some HC-05 modules have onboard 3.3V regulation. Always check your module specifications.

---

## 📌 Pin Configuration

| HC-05 Pin | ATmega16 Pin | Description                   |
| --------- | ------------ | ----------------------------- |
| VCC       | 5V           | Power supply                  |
| GND       | GND          | Ground                        |
| TXD       | RXD (PD0)    | HC-05 TX → ATmega16 RX        |
| RXD       | TXD (PD1)    | HC-05 RX ← ATmega16 TX        |
| KEY / EN  | PB0          | Used to enter AT Command Mode |
| STATE     | -            | Optional (connection status)  |

### UART Settings
- Baud Rate: **9600**
- Data Bits: **8**
- Stop Bits: **1**
- Parity: **None**
- UBRR value (for 8 MHz): **51**

---

## 💻 Software Requirements

| Tool               | Version / Notes              |
| ------------------ | ---------------------------- |
| CodeVisionAVR      | Recommended                  |
| Proteus            | **Version 8**                |
| Bluetooth Terminal | Android / Windows app        |
| Programmer         | USBasp / AVRDUDESS / ProgISP |

---

## ⚙️ How It Works

1. On startup, the KEY pin (PB0) is set **HIGH** to enter **AT Command Mode**.
2. The following AT commands are sent to configure the module.
3. After configuration, KEY pin is set **LOW** to return to **Data Mode**.
4. The microcontroller continuously sends messages via Bluetooth.

---

## 📡 AT Commands Used

| Command            | Description                    | Value     |
| ------------------ | ------------------------------ | --------- |
| `AT`               | Test communication             | -         |
| `AT+NAME=HC05`     | Set Bluetooth device name      | HC05      |
| `AT+ROLE=0`        | Set role to Slave              | 0 = Slave |
| `AT+CMODE=1`       | Allow connection to any device | 1         |
| `AT+PSWD=1234`     | Set pairing password           | 1234      |
| `AT+UART=9600,0,0` | Set baud rate                  | 9600,0,0  |

---

## 📦 Proteus Library Installation

This project uses a custom **HC-05 Bluetooth Module** library for Proteus.

### Installation Steps:

1. Download the library file from:
   ```
   docs/HC-05 Bluetooth Module Library.zip
   ```

2. Extract the ZIP file.

3. Copy the extracted files (usually `.LIB`, `.IDX`, and model files) into your Proteus library folder:

   **Typical path:**
   ```
   C:\Program Files (x86)\Labcenter Electronics\Proteus 8 Professional\LIBRARY
   ```

4. Restart Proteus completely.

5. Search for **"HC-05"** or **"Bluetooth"** in the component list.

> If the component still does not appear, go to **Library → Library Manager** and make sure the new library is enabled.

---

## 🔌 Circuit Diagram

The complete circuit is available in the Proteus simulation file:

📁 `proteus/HC-05.pdsprj`

Open it with **Proteus 8** (after installing the library).

---

## 🚀 How to Use

### 1. Simulation (Proteus 8)

1. Install the HC-05 library (see above).
2. Open `proteus/HC-05.pdsprj`.
3. Load the hex file into ATmega16:
   - `firmware/HC-05.hex`
4. Run the simulation.
5. Use the Virtual Terminal connected to the HC-05 to observe the transmitted data.

### 2. Real Hardware

1. Open `firmware/HC-05.c` in **CodeVisionAVR**.
2. Compile and generate the `.hex` file.
3. Program the ATmega16.
4. Connect the HC-05 module according to the pin configuration.
5. Power on the circuit.
6. Pair your phone with the device named **HC05** (password: `1234`).
7. Open a Bluetooth Terminal app and observe the messages:
   - `Hello from ATmega16!`
   - `HC05 is ready.`

---

## 📁 Project Structure

```
02-hc05-bluetooth/
├── firmware/
│   ├── HC-05.c              # Source code
│   └── HC-05.hex            # Compiled hex file
├── proteus/
│   └── HC-05.pdsprj         # Proteus 8 simulation file
├── docs/
│   ├── HC-05 Bluetooth Module Library.zip
│   ├── demo.png
│   └── گزارش کار آزمایشگاه سخت افزار - ماژول بلوتوث.pdf
└── README.md                # This file
```

---

## 🎥 Demo

![Demo Screenshot](./docs/demo.png)

> You can replace or add more images/videos here.

---

## 📝 Notes

- Make sure the HC-05 is in **AT Command Mode** during configuration (KEY pin HIGH).
- Some HC-05 modules require the KEY pin to be HIGH **before** powering the module.
- Default baud rate of many HC-05 modules is 9600, but some are set to 38400 in AT mode.
- Use a voltage divider on the RX pin of HC-05 if your module is strictly 3.3V tolerant.
- After successful configuration, the module will appear as **HC05** when scanning for Bluetooth devices.

---

## 📄 Related Files

- Lab Report (PDF): [`docs/گزارش کار آزمایشگاه سخت افزار - ماژول بلوتوث.pdf`](./docs/گزارش%20کار%20آزمایشگاه%20سخت%20افزار%20-%20ماژول%20بلوتوث.pdf)
- Proteus Library: [`docs/HC-05 Bluetooth Module Library.zip`](./docs/HC-05%20Bluetooth%20Module%20Library.zip)

---

**Author:** Sobhan Rasoulzadeh Asl  
**Part of:** [hardware-lab-avr-atmega16](https://github.com/Sobhan-SRZA/hardware-lab-avr-atmega16)