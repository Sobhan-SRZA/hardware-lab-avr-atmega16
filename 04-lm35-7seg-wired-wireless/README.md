# 04 – LM35 + 7-Segment Display (Wired & Wireless)

Digital temperature measurement and transmission system using **LM35** sensor and **2-digit 7-segment display**, based on the **ATmega16** microcontroller.  
Supports both **wired (UART)** and **wireless (RF 433 MHz)** communication between transmitter and receiver units.

---

## 📋 Table of Contents

- [04 – LM35 + 7-Segment Display (Wired \& Wireless)](#04--lm35--7-segment-display-wired--wireless)
  - [📋 Table of Contents](#-table-of-contents)
  - [📖 Overview](#-overview)
  - [✨ Features](#-features)
  - [🛠 Hardware Requirements](#-hardware-requirements)
  - [📌 Pin Configuration](#-pin-configuration)
    - [Transmitter](#transmitter)
    - [Receiver (Common Anode)](#receiver-common-anode)
  - [💻 Software Requirements](#-software-requirements)
  - [⚙️ How It Works](#️-how-it-works)
  - [🔌 Circuit Diagrams](#-circuit-diagrams)
  - [🚀 How to Use](#-how-to-use)
    - [1. Simulation (Proteus 8)](#1-simulation-proteus-8)
    - [2. Real Hardware](#2-real-hardware)
  - [📁 Project Structure](#-project-structure)
  - [🎥 Demo](#-demo)
  - [📝 Notes](#-notes)
  - [📄 Related Files](#-related-files)

---

## 📖 Overview

This project implements a temperature measurement system with two separate units:

- **Transmitter Unit**: Reads temperature from the LM35 sensor using the ADC and sends the value via UART (wired) or RF 433 MHz module (wireless).
- **Receiver Unit**: Receives the temperature data and displays it on a 2-digit 7-segment display using multiplexing.

The project supports both **Common Anode** and **Common Cathode** 7-segment displays.

- **Microcontroller:** ATmega16  
- **Sensor:** LM35 (Analog)  
- **Display:** 2-digit 7-Segment (Common Anode / Common Cathode)  
- **Communication:** UART (Wired) / RF 433 MHz (Wireless)  
- **Compiler:** CodeVisionAVR  
- **Simulation:** Proteus 8  

---

## ✨ Features

- Real-time temperature measurement using LM35
- Temperature displayed on 2-digit 7-segment display
- Support for both **Wired (UART)** and **Wireless (RF 433 MHz)** modes
- Support for both **Common Anode** and **Common Cathode** displays
- Multiplexed 7-segment display (using Timer0 interrupt)
- Leading zero blanking
- 8 MHz system clock
- UART baud rate: 9600
- Clean interrupt-driven receiver code

---

## 🛠 Hardware Requirements

| Component                 | Quantity | Description                           |
| ------------------------- | -------- | ------------------------------------- |
| ATmega16                  | 2        | One for Transmitter, one for Receiver |
| LM35                      | 1        | Analog temperature sensor             |
| 2-digit 7-Segment Display | 1        | Common Anode or Common Cathode        |
| BC557 (PNP) Transistors   | 2        | Digit drivers (for Common Anode)      |
| RF 433 MHz Transmitter    | 1        | Optional (Wireless mode)              |
| RF 433 MHz Receiver       | 1        | Optional (Wireless mode)              |
| Crystal 8 MHz             | 2        | System clock                          |
| Capacitors 22pF           | 4        | For crystals                          |
| Power Supply 5V           | 2        | Regulated                             |

---

## 📌 Pin Configuration

### Transmitter

| Peripheral  | ATmega16 Pin | Description              |
| ----------- | ------------ | ------------------------ |
| LM35 Output | PA0 (ADC0)   | Analog temperature input |
| UART TX     | PD1 (TXD)    | Data transmission        |

**ADC Settings:**
- Reference Voltage: **Internal 2.56V**
- Channel: **ADC0**
- Prescaler: **64**
- Formula: `Temperature (°C) = ADC_Value / 4`

### Receiver (Common Anode)

| Peripheral         | ATmega16 Pin | Description          |
| ------------------ | ------------ | -------------------- |
| 7-Segment Segments | PB0 – PB6    | a, b, c, d, e, f, g  |
| Digit Tens Select  | PC0          | Via BC557 transistor |
| Digit Units Select | PC1          | Via BC557 transistor |
| UART RX            | PD0 (RXD)    | Data reception       |

---

## 💻 Software Requirements

| Tool          | Version / Notes              |
| ------------- | ---------------------------- |
| CodeVisionAVR | Recommended                  |
| Proteus       | **Version 8**                |
| Programmer    | USBasp / AVRDUDESS / ProgISP |

---

## ⚙️ How It Works

1. The **Transmitter** reads the LM35 sensor via ADC (using internal 2.56V reference).
2. Temperature is calculated as:  
   ```c
   Temperature (°C) = ADC_Value / 4
   ```
3. The temperature value (0–99 °C) is sent as a single byte via UART every 1 second.
4. In **wireless mode**, the UART signal is connected to an RF 433 MHz transmitter module.
5. The **Receiver** receives the data through UART interrupt.
6. Timer0 generates a 1 ms interrupt for multiplexing the two 7-segment digits.
7. The received temperature is split into tens and units digits and displayed.

---

## 🔌 Circuit Diagrams

Proteus simulation files are available for all variants:

| File                             | Description                        |
| -------------------------------- | ---------------------------------- |
| `lm35-7seg-anode-wire.pdsprj`    | Common Anode + Wired               |
| `lm35-7seg-anode-rf433.pdsprj`   | Common Anode + Wireless (RF 433)   |
| `lm35-7seg-cathode-wire.pdsprj`  | Common Cathode + Wired             |
| `lm35-7seg-cathode-rf433.pdsprj` | Common Cathode + Wireless (RF 433) |

---

## 🚀 How to Use

### 1. Simulation (Proteus 8)

1. Open the desired `.pdsprj` file from the `proteus/` folder.
2. Load the corresponding hex files:
   - Transmitter → `firmware/transmitter.hex`
   - Receiver → `firmware/anode-receiver.hex` or `cathode-receiver.hex`
3. Run the simulation.
4. Adjust the LM35 voltage to change the temperature.

### 2. Real Hardware

1. Open the source files in **CodeVisionAVR**.
2. Compile and generate the `.hex` files.
3. Program both ATmega16 microcontrollers.
4. Connect the hardware according to the pin configuration.
5. For wireless mode, connect TX of the transmitter to the RF 433 MHz TX module and RX of the receiver to the RF 433 MHz RX module.
6. Power on both units. The temperature should appear on the 7-segment display.

---

## 📁 Project Structure

```
04-lm35-7seg-wired-wireless/
├── firmware/
│   ├── transmitter.c           # Transmitter source code
│   ├── transmitter.hex
│   ├── anode-receiver.c        # Common Anode receiver
│   ├── anode-receiver.hex
│   ├── cathode-receiver.c      # Common Cathode receiver
│   └── cathode-receiver.hex
├── proteus/
│   ├── lm35-7seg-anode-wire.pdsprj
│   ├── lm35-7seg-anode-rf433.pdsprj
│   ├── lm35-7seg-cathode-wire.pdsprj
│   └── lm35-7seg-cathode-rf433.pdsprj
├── docs/
│   ├── demo.png
│   └── گزارش کار آزمایشگاه سخت افزار - سیستم انتقال داده دما از سنسور LM35 به نمایشگر ۷ سگمنت (سیمی و بی_سیم).pdf
└── README.md
```

---

## 🎥 Demo

![Demo Screenshot](./docs/demo.png)

---

## 📝 Notes

- The transmitter uses the **internal 2.56V** ADC reference for better accuracy with LM35.
- Timer0 is configured in CTC mode to generate a 1 ms interrupt for display multiplexing.
- Leading zero is blanked on the tens digit.
- Make sure both microcontrollers use the same baud rate (9600) and clock frequency (8 MHz).
- Fuse bits should be configured for external 8 MHz crystal.

---

## 📄 Related Files

- Lab Report (PDF): [`docs/گزارش کار آزمایشگاه سخت افزار - سیستم انتقال داده دما از سنسور LM35 به نمایشگر ۷ سگمنت (سیمی و بی_سیم).pdf`](./docs/گزارش%20کار%20آزمایشگاه%20سخت%20افزار%20-%20سیستم%20انتقال%20داده%20دما%20از%20سنسور%20LM35%20به%20نمایشگر%20۷%20سگمنت%20(سیمی%20و%20بی_سیم).pdf)

---

**Author:** Sobhan Rasoulzadeh Asl  
**Part of:** [hardware-lab-avr-atmega16](https://github.com/Sobhan-SRZA/hardware-lab-avr-atmega16)