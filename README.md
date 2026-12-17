# Hardware Lab – ATmega16 Projects

A collection of practical embedded systems projects developed for the **Hardware Laboratory** course using the **ATmega16** microcontroller.

This repository contains complete source codes, Proteus simulation files, hex files, and documentation for several classic interfacing and communication experiments.

---

## 📋 Table of Contents

- [Projects Overview](#-projects-overview)
- [Hardware Requirements](#-hardware-requirements)
- [Software Requirements](#-software-requirements)
- [Repository Structure](#-repository-structure)
- [Projects](#-projects)
- [Demo](#-demo)
- [How to Use](#-how-to-use)
- [License](#-license)
- [Author](#-author)

---

## 📂 Projects Overview

| #   | Project                                 | Description                                                                             | Link                                              |
| --- | --------------------------------------- | --------------------------------------------------------------------------------------- | ------------------------------------------------- |
| 01  | **LM35 + LCD**                          | Digital thermometer using LM35 temperature sensor and 16×2 LCD                          | [README](./01-lm35-lcd/README.md)                 |
| 02  | **HC-05 Bluetooth**                     | Configuration and data transmission using HC-05 Bluetooth module                        | [README](./02-hc05-bluetooth/README.md)           |
| 03  | **LM35 + LCD + RF433**                  | Wireless temperature transmission using RF 433 MHz modules                              | [README](./03-lm35-lcd-rf433/README.md)           |
| 04  | **LM35 + 7-Segment (Wired & Wireless)** | Temperature display on 7-segment (Common Anode / Cathode) with wired and wireless modes | [README](./04-lm35-7seg-wired-wireless/README.md) |

---

## 🛠 Hardware Requirements

### Common Components
- ATmega16 microcontroller
- 16 MHz crystal + capacitors (or internal 8 MHz RC oscillator depending on project)
- Power supply (5V regulated)
- Breadboard / PCB
- Connecting wires

### Project-Specific Components
- **LM35** temperature sensor
- **16×2 LCD** (HD44780 compatible)
- **HC-05** Bluetooth module
- **RF 433 MHz** Transmitter & Receiver modules
- **7-Segment displays** (Common Anode / Common Cathode)
- Resistors, capacitors, and other passive components as needed

---

## 💻 Software Requirements

| Tool                         | Purpose                                    |
| ---------------------------- | ------------------------------------------ |
| **CodeVisionAVR**            | Main compiler / IDE used in these projects |
| **Proteus**                  | Circuit simulation                         |
| **AVRDUDESS** or **ProgISP** | Programming the microcontroller            |
| **Git**                      | Version control                            |

> **Note:** Most projects are written for **CodeVisionAVR**. You can port them to Atmel Studio / Microchip Studio if needed.

---

## 📁 Repository Structure

```
hardware-lab-avr-atmega16/
├── 01-lm35-lcd/
│   ├── firmware/          # Source code (.c) + Hex file
│   ├── proteus/           # Proteus simulation file
│   ├── docs/              # Lab report / documentation
│   └── README.md
├── 02-hc05-bluetooth/
│   ├── firmware/
│   ├── proteus/
│   ├── docs/
│   └── README.md
├── 03-lm35-lcd-rf433/
│   ├── firmware/          # Transmitter + Receiver
│   ├── proteus/
│   ├── docs/
│   └── README.md
├── 04-lm35-7seg-wired-wireless/
│   ├── firmware/          # Transmitter + Anode/Cathode Receivers
│   ├── proteus/
│   └── README.md
├── LICENSE
└── README.md              # This file
```

---

## 🧪 Projects

### 01 – LM35 + LCD Digital Thermometer
Reads temperature from LM35 sensor using ADC and displays it on a 16×2 LCD.

→ [Detailed README](./01-lm35-lcd/README.md)

### 02 – HC-05 Bluetooth Module
Configures the HC-05 module via AT commands and sends data over Bluetooth.

→ [Detailed README](./02-hc05-bluetooth/README.md)

### 03 – Wireless Temperature Monitoring (RF 433 MHz)
Transmits temperature data wirelessly using RF 433 MHz modules and displays it on the receiver side with LCD.

→ [Detailed README](./03-lm35-lcd-rf433/README.md)

### 04 – LM35 + 7-Segment Display (Wired & Wireless)
Displays temperature on 7-segment displays. Supports both Common Anode and Common Cathode, with wired and wireless versions.

→ [Detailed README](./04-lm35-7seg-wired-wireless/README.md)

---

## 🎥 Demo

> **Screenshots and demo videos will be added here.**

### Project 01 – LM35 + LCD
![LM35 LCD Demo](./01-lm35-lcd/docs/demo.png)

<!-- Add your video link here -->
<!-- [Watch Demo Video](https://youtube.com/...) -->

### Project 02 – HC-05 Bluetooth
![HC-05 Demo](./02-hc05-bluetooth/docs/demo.png)

### Project 03 – RF 433 MHz
![Wire Test Demo](./03-lm35-lcd-rf433/docs/demo2.png)
![RF433 Demo](./03-lm35-lcd-rf433/docs/demo1.png)

### Project 04 – 7-Segment
![7-Segment Demo](./04-lm35-7seg-wired-wireless/docs/demo.png)

---

## 🚀 How to Use

1. Clone the repository:
   ```bash
   git clone https://github.com/Sobhan-SRZA/hardware-lab-avr-atmega16.git
   ```

2. Open the desired project folder.

3. Open the `.c` file in **CodeVisionAVR** and compile it, or use the ready `.hex` file.

4. Open the Proteus (`.pdsprj`) file to simulate the circuit.

5. Program the ATmega16 using a suitable programmer (USBasp, etc.).

---

## 📄 License

This project is licensed under the **MIT License**.  
See the [LICENSE](./LICENSE) file for details.

---

## 👤 Author

**Sobhan Rasoulzadeh Asl**  
GitHub: [Sobhan-SRZA](https://github.com/Sobhan-SRZA)

---

⭐ If you found this repository useful, feel free to give it a star!