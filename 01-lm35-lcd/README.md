# 01 – LM35 + LCD Digital Thermometer

Digital temperature measurement system using **LM35** sensor and **16×2 LCD** display, based on the **ATmega16** microcontroller.

---

## 📋 Table of Contents

- [01 – LM35 + LCD Digital Thermometer](#01--lm35--lcd-digital-thermometer)
  - [📋 Table of Contents](#-table-of-contents)
  - [📖 Overview](#-overview)
  - [✨ Features](#-features)
  - [🛠 Hardware Requirements](#-hardware-requirements)
  - [📌 Pin Configuration](#-pin-configuration)
    - [ADC Settings](#adc-settings)
  - [💻 Software Requirements](#-software-requirements)
  - [⚙️ How It Works](#️-how-it-works)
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

This project implements a simple digital thermometer. The LM35 analog temperature sensor is connected to the ADC of the ATmega16. The measured temperature is converted to Celsius and continuously displayed on a 16×2 character LCD.

- **Microcontroller:** ATmega16
- **Sensor:** LM35 (Analog)
- **Display:** 16×2 LCD (HD44780 compatible)
- **Compiler:** CodeVisionAVR
- **Simulation:** Proteus 8

---

## ✨ Features

- Real-time temperature measurement
- Temperature displayed in **Celsius (°C)**
- 10-bit ADC resolution
- Update rate: every 500 ms
- Clean and readable LCD interface
- Startup welcome message

---

## 🛠 Hardware Requirements

| Component              | Quantity | Description                    |
| ---------------------- | -------- | ------------------------------ |
| ATmega16               | 1        | Microcontroller                |
| LM35                   | 1        | Analog temperature sensor      |
| 16×2 LCD               | 1        | Character LCD (HD44780)        |
| 10kΩ Potentiometer     | 1        | LCD contrast adjustment        |
| Crystal 8 MHz / 16 MHz | 1        | (Optional – depending on fuse) |
| Capacitors 22pF        | 2        | For crystal                    |
| Power Supply 5V        | 1        | Regulated                      |
| Breadboard / PCB       | 1        | -                              |

---

## 📌 Pin Configuration

| Peripheral   | ATmega16 Pin | Description                |
| ------------ | ------------ | -------------------------- |
| LM35 Output  | PA0 (ADC0)   | Analog temperature input   |
| LCD Data Bus | PORTD        | D0–D7 connected to PD0–PD7 |
| LCD RS       | PD0*         | Register Select            |
| LCD EN       | PD1*         | Enable                     |
| LCD RW       | GND          | Write only mode            |

> *Note: In this project the entire PORTD is used for the LCD (using CodeVisionAVR `alcd` library with `__lcd_port = 0x12`).

### ADC Settings
- Reference Voltage: **AVCC (5V)**
- Channel: **ADC0**
- Prescaler: **64**
- Resolution: **10-bit**

---

## 💻 Software Requirements

| Tool          | Version / Notes              |
| ------------- | ---------------------------- |
| CodeVisionAVR | Recommended                  |
| Proteus       | **Version 8**                |
| Programmer    | USBasp / AVRDUDESS / ProgISP |

---

## ⚙️ How It Works

1. The LM35 sensor outputs **10 mV per °C**.
2. The ADC converts the analog voltage to a 10-bit digital value (0–1023).
3. Temperature is calculated using the formula:

```c
Temperature (°C) = (ADC_Value × 500) / 1024
```

4. The result is formatted and displayed on the LCD.

---

## 🔌 Circuit Diagram

The complete circuit is available in the Proteus simulation file:

📁 `proteus/LM35-LCD.pdsprj`

Open it with **Proteus 8**.

---

## 🚀 How to Use

### 1. Simulation (Proteus 8)

1. Open `proteus/LM35-LCD.pdsprj` in Proteus 8.
2. Double-click on the ATmega16 and load the hex file:
   - `firmware/LM35-LCD.hex`
3. Run the simulation.
4. You can change the temperature by adjusting the LM35 voltage (or use the virtual terminal if configured).

### 2. Real Hardware

1. Open `firmware/LM35-LCD.c` in **CodeVisionAVR**.
2. Compile the project and generate the `.hex` file.
3. Program the ATmega16 using a suitable programmer.
4. Connect the hardware according to the pin configuration above.
5. Power on the circuit. You should see the temperature displayed on the LCD.

---

## 📁 Project Structure

```
01-lm35-lcd/
├── firmware/
│   ├── LM35-LCD.c          # Source code
│   └── LM35-LCD.hex        # Compiled hex file
├── proteus/
│   └── LM35-LCD.pdsprj     # Proteus 8 simulation file
├── docs/
│   ├── demo.png            # Demo screenshot
│   └── گزارش کار آزمایشگاه سخت افزار - LM35 ATmega16 LCD.pdf
└── README.md               # This file
```

---

## 🎥 Demo

![Demo Screenshot](./docs/demo.png)


---

## 📝 Notes

- Make sure the ADC reference voltage is correctly connected to AVCC (5V).
- LCD contrast must be adjusted using the 10kΩ potentiometer.
- The project uses the **CodeVisionAVR** alphanumeric LCD library (`alcd.h`).
- Fuse bits should be configured according to your clock source (Internal RC or External Crystal).

---

## 📄 Related Files

- Lab Report (PDF): [`docs/گزارش کار آزمایشگاه سخت افزار - LM35 ATmega16 LCD.pdf`](./docs/گزارش%20کار%20آزمایشگاه%20سخت%20افزار%20-%20LM35%20ATmega16%20LCD.pdf)

---

**Author:** Sobhan Rasoulzadeh Asl  
**Part of:** [hardware-lab-avr-atmega16](https://github.com/Sobhan-SRZA/hardware-lab-avr-atmega16)