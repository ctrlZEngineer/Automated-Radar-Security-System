<div align="center">

# 📡 Automated Radar Security System

**360° Microwave Doppler Perimeter Sentry powered by Arduino UNO & RCWL-0516**

*An Applied Physics semester project demonstrating microwave Doppler shift detection, digital signal debouncing, and real-time perimeter alerting.*

</div>

---

## 📖 Project Overview

Traditional infrared (IR) motion sensors suffer from a narrow field of view, short detection range, and sensitivity to ambient light or temperature. This project replaces IR sensing with the **RCWL-0516 Microwave Doppler Radar Module**, which emits continuous **3.2 GHz** radio waves to generate a **360° volumetric detection dome** up to **7 meters** in radius—capable of penetrating glass, smoke, and thin walls.

An **Arduino UNO** acts as the central controller, applying a software **debounce verification filter** to ignore electromagnetic noise before triggering visual hazard LEDs and an alternating dual-tone audio siren.

---

## ✨ Key Features

- **360° Volumetric Detection:** Omnidirectional microwave sensing up to **7.0 meters** with no rotating parts required.
- **Doppler Shift Principle:** Detects frequency changes in reflected radio waves caused by moving objects regardless of lighting conditions.
- **Smart Debounce Filtering:** Requires **8 consecutive positive detections** (`triggerThreshold = 8`) to eliminate false alarms from EM glitches.
- **Dual-State Console Indicators:**
  - 🟢 **Patrol Mode (Secure):** 3× Green LEDs solid ON, Red LEDs OFF, Buzzer silent.
  - 🔴 **Breach Mode (Alert):** Green LEDs OFF, 3× Red LEDs solid ON, 3× Active Buzzers sounding a warble siren.
- **Non-Blocking Siren:** Alternates between **1000 Hz** and **1500 Hz** every **100 ms** using `millis()` for urgent acoustic alerting.
- **Serial Telemetry:** Real-time status logs streamed over UART (`9600 baud`).
- **Self-Contained Enclosure:** Custom chassis with overhead radar mount and front-facing ON/OFF toggle switch and LED panel.

---

## 🧠 System Architecture

```mermaid
flowchart LR
    A["RCWL-0516\nMicrowave Radar (3.2 GHz)"] -->|"Digital OUT (Pin D2)"| B["Arduino UNO\nDebounce Filter\n(Threshold = 8)"]
    B -->|"Pin D4 (220Ω)"| C["3× Green LEDs\n(Patrol Mode)"]
    B -->|"Pin D5 (220Ω)"| D["3× Red LEDs\n(Alert Mode)"]
    B -->|"Pin D6"| E["3× Active Buzzers\n(1000Hz / 1500Hz Siren)"]
    B -->|"UART 9600 baud"| F["Serial Monitor\nStatus Logs"]
```

---

## 🛠️ Hardware & Components

| Component | Quantity | Purpose |
| :--- | :---: | :--- |
| Arduino UNO | 1 | Central microcontroller running detection & alert logic |
| RCWL-0516 Radar Module | 1 | 3.2 GHz microwave Doppler motion sensor (360° range) |
| Green LEDs | 3 | Front-panel **Patrol Mode** (secure) indicators |
| Red LEDs | 3 | Front-panel **Alert Mode** (breach) indicators |
| Active Buzzers | 3 | Parallel high-intensity audio siren array |
| 220 Ω Resistors | 2 | Current-limiting protection for LED branches |
| 100 µF Capacitors | 2 | Power rail smoothing & electrical noise suppression |
| Toggle Switch | 1 | Main ON/OFF power control |
| 4× Battery Holder + Cells | 1 + 4 | Portable power supply |
| Breadboard & Jumper Wires | — | Modular prototyping and interconnections |

> **Note:** All modules share a **Common Ground (GND)** rail to prevent floating logic signals.

---

## 🔌 Pin Mapping

| Arduino Pin | Connected Component | Direction | Notes |
| :---: | :--- | :---: | :--- |
| `D2` | RCWL-0516 `OUT` | `INPUT` | Goes `HIGH` on motion detection |
| `D4` | 3× Green LEDs (via 220 Ω) | `OUTPUT` | `HIGH` in Patrol Mode |
| `D5` | 3× Red LEDs (via 220 Ω) | `OUTPUT` | `HIGH` in Alert Mode |
| `D6` | 3× Active Buzzers (parallel) | `OUTPUT` | Alternating 1000 Hz / 1500 Hz tone |
| `5V / GND` | Power & Common Ground | Power | Shared across sensor and loads |

---

## 📊 Technical Specifications

| Parameter | Standard Operation (Patrol) | Alert Response (Breach) |
| :--- | :--- | :--- |
| **Operating Frequency** | 3.2 GHz (Microwave) | 3.2 GHz (Microwave) |
| **Current Draw** | ~35 mA (Nominal) | ~120 mA (Peak Alert) |
| **Detection Range** | 0.5 – 7.0 meters | 360° Volumetric Envelope |
| **Audio Alert Frequency** | Silent | 1000 Hz / 1500 Hz Warble (100 ms) |
| **Filter Latency** | Real-time continuous polling | ~120 ms verification window |
| **Serial Baud Rate** | 9600 bps | 9600 bps |

---

## 📁 Repository Structure

```text
automated-radar-security-system/
├── src/
│   └── radar_security_system.ino      # Arduino UNO control firmware
├── docs/
│   ├── Applied Physics Project Report.docx
│   └── Radar Security System.pptx
├── .gitignore
└── README.md
```

---

## 🚀 Getting Started

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/ctrlZEngineer/automated-radar-security-system.git](https://github.com/ctrlZEngineer/automated-radar-security-system.git)
   cd automated-radar-security-system
   ```
2. **Wire the hardware** according to the [Pin Mapping](#-pin-mapping) table above.
3. **Open the firmware** in the [Arduino IDE](https://www.arduino.cc/en/software):
   - Open `src/radar_security_system.ino`.
   - Select **Board:** `Arduino Uno`.
   - Select the correct **COM Port**.
4. **Upload** the sketch to your Arduino UNO.
5. **Monitor telemetry (optional):** Open the **Serial Monitor** at `9600` baud to see:
   ```text
   Sentry Radar Status: ONLINE. Monitoring static perimeter...
   ALERT: INTRUDER LOCATED! SYSTEM ARMED.
   ```

---

## 🎥 Demo

[[https://img.shields.io/badge/Watch%20Demo-Google%20Drive-4285F4?style=for-the-badge&logo=googledrive&logoColor=white]](https://drive.google.com/file/d/1zhkFFFYYLLeIsN50giekoEm6Atbrk8o-/view?usp=sharing)

Moving a hand or object inside the 7-meter perimeter switches the console from **Green (Patrol)** to **Red (Alert)** with the alternating buzzer siren; once motion stops, it automatically resets to Patrol Mode.

---

## 🧱 Engineering Challenges & Solutions

1. **Soldering Reliability:** Initial manual soldering for the front-panel LED array resulted in weak connections. Re-soldered the joints with guidance from senior lab peers for clean electrical continuity.
2. **LED Burnout Protection:** Early prototypes drove LEDs directly without current limiting, causing two burnouts. Added **220 Ω current-limiting resistors** in series with the LED branches to safely regulate current.
3. **Servo Gear Failure & Simplification:** A servo motor originally planned to rotate the sensor stripped its gears the night before submission. We removed it after verifying that the RCWL-0516 naturally provides **360° omnidirectional coverage**, making the mechanical sweep unnecessary and improving overall reliability.

---

## 🔮 Future Improvements

- **Camera Integration:** Add a webcam or ESP32-CAM module to capture images upon breach detection.
- **Wireless Alerts:** Integrate Bluetooth (HC-05) or Wi-Fi (ESP8266/ESP32) for mobile notifications.
- **Target Classification:** Pair visual capture with basic object/authorized-person recognition to reduce nuisance alerts.
- **PCB Enclosure:** Move from breadboard wiring to a soldered perfboard or custom PCB for durability.

---

## 👥 Team & Credits

**Namal University Mianwali** — *Department of Computer Science*  
**Course:** Applied Physics (Spring 2026)  
**Instructor:** Dr. Zia ur Rehman  
**Submission Date:** June 10, 2026

| # | Name | Registration Number |
| :-: | :--- | :--- |
| 1 | Adeel Ahmad Subhani | `NUM-BSCS-2025-02` |
| 2 | Atayyib Hassan | `NUM-BSCS-2025-12` |
| 3 | Talha Nawaz | `NUM-BSCS-2025-58` |

---

## 📄 License

This project is open-source for educational and academic reference.
