# 🚪 RFID Door Access System with Arduino

> A secure, user-friendly access control system using RFID cards, LCD display, LEDs, buzzer, and motor driver (L298N) for door lock simulation.

---

## ⚙️ Hardware Requirements

| Component            | Quantity  | Notes                                                 |
| -------------------- | --------- | ----------------------------------------------------- |
| Arduino Uno/Nano     | 1         | Main controller                                       |
| MFRC522 RFID Reader  | 1         | Reads UID from RFID cards/tags                        |
| I2C 16x2 LCD Display | 1         | Shows status: “Scan card”, “Welcome”, “Access Denied” |
| L298N Motor Driver   | 1         | Simulates door lock/unlock with 12V motor or solenoid |
| Buzzer (Passive)     | 1         | Alerts on access denied                               |
| LEDs (Blue + Red)    | 2         | Visual feedback: Blue = Allowed, Red = Denied         |
| 12V Power Supply     | 1         | Powers L298N + motor/solenoid                         |
| Jumper Wires         | As needed | For connections                                       |
| Breadboard           | 1         | Optional for prototyping                              |

---

## 🔌 Wiring (Câblage)

### 📺 Arduino ↔ I2C LCD

| LCD Pin | Arduino Pin |
| ------- | ----------- |
| VCC     | 5V          |
| GND     | GND         |
| SDA     | A4          |
| SCL     | A5          |

---

### 🧲 Arduino ↔ MFRC522 RFID

| RC522 Pin | Arduino Pin |
| --------- | ----------- |
| SDA       | D10         |
| SCK       | D13         |
| MOSI      | D11         |
| MISO      | D12         |
| RST       | D7          |
| 3.3V      | 3.3V        |
| GND       | GND         |

---

### 🔊 Arduino ↔ Buzzer

| Buzzer Pin | Arduino Pin |
| ---------- | ----------- |
| Signal     | D4          |
| GND        | GND         |

---

### 💡 Arduino ↔ LEDs

| LED        | Arduino Pin             |
| ---------- | ----------------------- |
| Blue LED   | D5                      |
| Red LED    | D6                      |
| GND (both) | GND via resistor (220Ω) |

---

### 🚪 Arduino ↔ L298N (for Door Lock Simulation)

| L298N Pin | Arduino Pin    | Notes                                |
| --------- | -------------- | ------------------------------------ |
| IN1       | D8             | Controls lock/unlock direction       |
| IN2       | GND            | Keep LOW if using only one direction |
| ENA       | 5V             | Enable motor (use 5V for full power) |
| GND       | GND            | Common ground with Arduino           |
| 12V Power | External 12V   | Powers motor/solenoid                |
| Motor Out | Motor/Solenoid | Connect lock mechanism here          |

> ⚠️ **Important**: L298N GND must be connected to Arduino GND. Use external 12V supply for motor — **do NOT power motor from Arduino!**

---

## 🔄 How It Works

1. **System Starts** → LCD shows: `Scan your card`
2. **User scans RFID card** → System reads UID
3. **If UID matches** allowed list:
   - ✅ LCD: `Welcome [Name]`
   - ✅ Blue LED turns ON
   - ✅ Relay/Motor (via D8) activates → “Unlocks door”
   - ✅ Waits 2 seconds → turns off
4. **If UID not found**:
   - ❌ LCD: `Wrong ID` + `Access Denied`
   - ❌ Red LED turns ON
   - ❌ Buzzer beeps (1kHz, 500ms)
5. **After every scan** → System resets to: `Scan your card`

---

## ❓ Why Each Hardware?

- **RFID Reader** → Identifies users securely via unique card UIDs.
- **LCD Display** → User-friendly feedback without serial monitor.
- **LEDs (Blue/Red)** → Instant visual status (Allowed/Denied).
- **Buzzer** → Audible alert for unauthorized access.
- **L298N + 12V** → Simulates real-world door lock (motor/solenoid). L298N handles higher voltage/current safely.
- **Arduino** → Brain of the system: reads, compares, controls outputs.

---

## 📦 GitHub Repository Setup

1. **Create new repo on GitHub**:  
   ➤ Go to [github.com/new](https://github.com/new)  
   ➤ Name: `RFID-Door-Access-System`  
   ➤ Description: _Arduino-based RFID access control with LCD, buzzer, and motor lock simulation._  
   ➤ Initialize with README? → **No** (we’ll upload ours)

2. **Clone repo locally**:
   ```bash
   git clone https://github.com/YOUR_USERNAME/RFID-Door-Access-System.git
   cd RFID-Door-Access-System
   ```
