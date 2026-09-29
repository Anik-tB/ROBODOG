# 🐕 ROBODOG — Smart AI Quadruped Surveillance & Rescue Robot

<div align="center">

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-red.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Framework: Arduino](https://img.shields.io/badge/Framework-Arduino%20C%2B%2B-00979D.svg)](https://www.arduino.cc/)
[![AI Vision: TensorFlow.js](https://img.shields.io/badge/AI%20Vision-TensorFlow.js-FF6F00.svg)](https://www.tensorflow.org/js)
[![Hardware: PCA9685](https://img.shields.io/badge/Hardware-PCA9685%20PWM-blue.svg)](https://www.adafruit.com/product/815)
[![Connectivity: GSM%20%7C%20GPS%20%7C%20WiFi](https://img.shields.io/badge/Connectivity-GSM%20%7C%20GPS%20%7C%20WiFi-success.svg)](#hardware-architecture)

**An intelligent 8-DOF quadruped robot featuring real-time AI object/human detection, satellite GPS geolocation, environmental hazardous gas monitoring, and automated cellular SMS emergency alerts.**

[Features](#-key-features) • [Architecture](#-system-architecture) • [Hardware Pinout](#-hardware-pinout--wiring) • [Folder Structure](#-repository-structure) • [Getting Started](#-getting-started) • [REST API](#-rest-api-documentation) • [Roadmap](#-future-roadmap)

</div>

---

## 📌 Project Overview

**ROBODOG** is an advanced biomimetic quadruped robotic platform engineered for autonomous surveillance, industrial inspection, and search-and-rescue operations. Powered by a dual-controller architecture (**ESP32 WROOM-32** for locomotion and sensor fusion, alongside an **AI-Thinker ESP32-CAM** for computer vision), ROBODOG can traverse rough terrains while identifying human subjects and sniffing out toxic gas leaks.

When an anomaly (such as a lost person or a combustible/harmful gas leak) is detected, ROBODOG immediately captures the exact satellite coordinates through its **NEO-6M GPS** module and dispatches an emergency alert with GPS coordinates via **SIM900A GSM SMS** to rescue personnel or the operator.

The robot is fully controllable through an onboard **Wi-Fi Captive Portal & Web Dashboard**, eliminating the need for any specialized native mobile app.

---

## 🚀 Key Features

- **🐾 8-DOF Quadruped Gait & Kinematics Engine:**
  - 8 servo actuators driven by a **PCA9685 16-Channel 12-bit PWM driver** over I2C at 50Hz.
  - Multi-gait locomotion: Walk forward, walk backward, turn left, turn right, stand pose, and low-power rest pose.
  - Soft-start motion sequencing and current-staggering delays to prevent brownouts.
  - Runtime digital subtrim calibration for each individual joint angle.

- **👁️ AI Computer Vision & Human Detection (ESP32-CAM):**
  - High-resolution real-time video streaming with OV2640 camera sensor.
  - AI object & human detection powered by **TensorFlow.js (COCO-SSD)**.
  - Real-time HTTP REST webhook triggering (`/api/detect?person=<count>`) to notify the main robot controller whenever humans are detected.

- **🛰️ Satellite Geolocation Telemetry (NEO-6M GPS):**
  - Dedicated hardware UART interfacing with **TinyGPS++** library.
  - Tracks latitude, longitude, altitude, speed, HDOP precision, and active satellite count.
  - Real-time position stamping on all telemetry logs and emergency messages.

- **📡 Cellular Emergency Dispatcher (SIM900A GSM/GPRS):**
  - Independent hardware UART running AT-command state machine.
  - Dispatches automated SMS alerts containing real-time GPS coordinates directly to mobile phones.
  - Integrated anti-spam rate limiting (configurable cooldown timer) to conserve cellular airtime.

- **☣️ Hazardous Gas Detection System (MQ Sensor):**
  - Continuous analog environmental air sampling via high-speed ADC (GPIO 34).
  - Triggers safety alerts and SMS emergency broadcasts when gas levels surpass safety thresholds (`GAS_THRESHOLD = 2000`).

- **📺 Real-Time OLED Status HUD (SSD1306 128x64):**
  - Monochromatic I2C graphic display showing live detected person count, GPS lock status, coordinates, satellite count, and gas concentration.

- **🌐 Captive Portal & Web Controller:**
  - Built-in Wi-Fi Access Point (`Sesame-Controller`) with automatic captive portal redirect.
  - Dual-mode networking: Supports SoftAP standalone mode and local Wi-Fi Station connection with mDNS (`sesame-robot.local`).
  - Sleek, modern dark-themed web dashboard with touch joystick, gait buttons, servo trim sliders, and live serial logs.

---

## 📐 System Architecture

```mermaid
flowchart TD
    subgraph VisionSystem ["📷 Vision Subsystem (ESP32-CAM)"]
        CAM[OV2640 Camera] --> ESP_CAM[ESP32-CAM Module]
        ESP_CAM --> TF[TensorFlow.js / COCO-SSD]
        TF -- "HTTP POST /api/detect" --> ESP_MAIN
    end

    subgraph MainSystem ["🧠 Main Controller (ESP32 WROOM-32)"]
        ESP_MAIN[ESP32 Master MCU]
        GPS[NEO-6M GPS] -- UART 1 --> ESP_MAIN
        SIM[SIM900A GSM] -- UART 2 --> ESP_MAIN
        GAS[MQ Gas Sensor] -- ADC (GPIO 34) --> ESP_MAIN
        ESP_MAIN -- I2C (0x3C) --> OLED[SSD1306 128x64 OLED]
        ESP_MAIN -- I2C (0x40) --> PCA[PCA9685 16-Ch PWM Driver]
    end

    subgraph Actuators ["🦿 Quadruped Actuation (8 Servos)"]
        PCA --> S1[CH0: R1 Front Right Hip]
        PCA --> S2[CH1: R2 Front Right Knee]
        PCA --> S3[CH2: L1 Front Left Hip]
        PCA --> S4[CH3: L2 Front Left Knee]
        PCA --> S5[CH4: R4 Rear Right Knee]
        PCA --> S6[CH5: R3 Rear Right Hip]
        PCA --> S7[CH6: L3 Rear Left Hip]
        PCA --> S8[CH7: L4 Rear Left Knee]
    end

    subgraph NetworkClient ["📱 Operator / Rescue Personnel"]
        PHONE[Smartphone / Tablet / PC] -- "Wi-Fi Web Dashboard / Captive Portal" --> ESP_MAIN
        SIM -- "Cellular SMS (GPS + Gas/Person Alert)" --> MOBILE[Emergency Phone / Operator]
    end
```

---

## 🔌 Hardware Pinout & Wiring

### 1. Main ESP32 Controller Pinout

| Peripheral / Module | Pin / Signal | ESP32 GPIO | Communication | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **PCA9685 PWM Driver** | SDA | `GPIO 21` | I2C (Address `0x40`) | Shared I2C Bus |
| **PCA9685 PWM Driver** | SCL | `GPIO 22` | I2C (Address `0x40`) | Shared I2C Bus |
| **SSD1306 OLED (128x64)** | SDA | `GPIO 21` | I2C (Address `0x3C`) | Shared I2C Bus |
| **SSD1306 OLED (128x64)** | SCL | `GPIO 22` | I2C (Address `0x3C`) | Shared I2C Bus |
| **NEO-6M GPS Module** | TX | `GPIO 16` (RX1) | HardwareSerial(1) | 9600 Baud |
| **NEO-6M GPS Module** | RX | `GPIO 17` (TX1) | HardwareSerial(1) | 9600 Baud |
| **SIM900A GSM Module** | TX | `GPIO 18` (RX2) | HardwareSerial(2) | 9600 Baud |
| **SIM900A GSM Module** | RX | `GPIO 19` (TX2) | HardwareSerial(2) | 9600 Baud |
| **MQ Gas Sensor** | AOUT | `GPIO 34` | Analog ADC Input | Threshold: 2000 |
| **Power Supply** | 5V / GND | `5V` / `GND` | Power Rails | Common Ground Essential |

### 2. PCA9685 Servo Channel Assignment

| Channel | Leg Position | Joint ID | Description |
| :---: | :--- | :---: | :--- |
| **CH0** | Front Right | `R1` | Front Right Hip / Upper Joint |
| **CH1** | Front Right | `R2` | Front Right Knee / Lower Joint |
| **CH2** | Front Left | `L1` | Front Left Hip / Upper Joint |
| **CH3** | Front Left | `L2` | Front Left Knee / Lower Joint |
| **CH4** | Rear Right | `R4` | Rear Right Knee / Lower Joint |
| **CH5** | Rear Right | `R3` | Rear Right Hip / Upper Joint |
| **CH6** | Rear Left | `L3` | Rear Left Hip / Upper Joint |
| **CH7** | Rear Left | `L4` | Rear Left Knee / Lower Joint |

> [!IMPORTANT]
> **Power Isolation:** Never power the 8 servo motors directly from the ESP32 5V pin or USB port! Servos generate significant current spikes under load. Use a dedicated high-current 5V–6V power supply (e.g., 2S Li-Po/Li-Ion battery with a 5A buck converter) connected directly to the PCA9685 power screw terminals, and ensure the grounds (GND) are common across all boards.

---

## 📁 Repository Structure

```text
ROBODOG/
├── MAIN CODE/
│   └── ROBODOG CODE/
│       └── sesame-firmware-main-PCA9685-final/
│           ├── sesame-firmware-main-PCA9685-final.ino  # Main firmware (ESP32 locomotion, sensors, SMS, web)
│           ├── captive-portal.h                        # Embedded HTML/CSS/JS responsive Web UI
│           └── movement-sequences.h                    # Gaits, poses, and servo coordinate definitions
│
├── AITHINKERCAM/
│   └── ObjectDetection_ESP32cam-main/
│       ├── LICENSE
│       ├── README.md
│       └── ObjectDetection_ESP32cam/
│           └── ObjectDetection_ESP32cam.ino            # ESP32-CAM firmware with browser TensorFlow.js
│
├── GPS MODULE/
│   └── sketch_sep13a/
│       └── sketch_sep13a.ino                           # Standalone diagnostic test for NEO-6M GPS
│
├── SIM MODULE/
│   └── sketch_sep15a/
│       └── sketch_sep15a.ino                           # Standalone diagnostic test for SIM900A GSM
│
└── README.md                                           # Project documentation
```

---

## 🛠️ Getting Started

### Prerequisites

1. **Arduino IDE** (v1.8.19 or v2.x recommended).
2. **ESP32 Board Package**:
   - In Arduino IDE, go to `File -> Preferences -> Additional Boards Manager URLs`.
   - Add: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`.
   - Install **esp32 by Espressif Systems** from the Boards Manager.
3. **Required Arduino Libraries**:
   - `Adafruit PWMServoDriver`
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `TinyGPSPlus` (by Mikal Hart)
   - `WiFi`, `WebServer`, `DNSServer`, `ESPmDNS`, `Wire` (Standard ESP32 Core libraries)

---

### Step 1: Flashing the Main ESP32 Firmware

1. Open `MAIN CODE/ROBODOG CODE/sesame-firmware-main-PCA9685-final/sesame-firmware-main-PCA9685-final.ino`.
2. Connect your main ESP32 development board via USB.
3. Select your board (`DOIT ESP32 DEVKIT V1` or `ESP32 Wrover Module`) and the appropriate COM port.
4. Customize configuration parameters if necessary:
   ```cpp
   // Wi-Fi Access Point credentials
   #define AP_SSID  "Sesame-Controller"
   #define AP_PASS  "12345678"

   // Emergency recipient phone number
   const char PHONE[] = "+xxxxxxxxxxxx"; // Enter your phone number with country code

   // Gas sensor alert threshold
   const int GAS_THRESHOLD = 2000;
   ```
5. Click **Upload**.

---

### Step 2: Flashing the AI-Thinker ESP32-CAM

1. Open `AITHINKERCAM/ObjectDetection_ESP32cam-main/ObjectDetection_ESP32cam/ObjectDetection_ESP32cam.ino`.
2. Connect the ESP32-CAM using an FTDI USB-to-TTL programmer:
   - FTDI `VCC (5V)` -> ESP32-CAM `5V`
   - FTDI `GND` -> ESP32-CAM `GND`
   - FTDI `TX` -> ESP32-CAM `U0R`
   - FTDI `RX` -> ESP32-CAM `U0T`
   - **Bridge `GPIO 0` to `GND` to enter flash mode.**
3. Select Board: `AI Thinker ESP32-CAM`.
4. Configure partition scheme: `Huge APP (3MB No OTA/1MB SPIFFS)`.
5. Click **Upload**. Once upload finishes, remove the jumper from `GPIO 0` to `GND` and press the Reset button.

---

### Step 3: Standalone Diagnostic Testing (Optional)

- **GPS Verification:** Upload `GPS MODULE/sketch_sep13a/sketch_sep13a.ino` to verify NMEA sentence decoding, satellite reception, and geographic coordinate validity.
- **GSM / SMS Verification:** Upload `SIM MODULE/sketch_sep15a/sketch_sep15a.ino` to verify AT command handshakes and test SMS transmission to your mobile phone.

---

## 📱 Operating the Robot

1. **Power On:** Supply power to the robot logic and servo power rail.
2. **Connect to Wi-Fi:**
   - On your phone or laptop, search for Wi-Fi network `Sesame-Controller`.
   - Enter password: `12345678`.
3. **Open Controller:**
   - The captive portal page will automatically open.
   - If not redirected automatically, navigate to `http://192.168.4.1` or `http://sesame-robot.local` in your browser.
4. **Locomotion Control:**
   - Tap **Forward**, **Backward**, **Turn Left**, **Turn Right**, **Stand**, or **Rest**.
   - Use the motor sliders in the dashboard to fine-tune individual leg angles and calibrate subtrims.
5. **AI Vision Feed:**
   - Access the ESP32-CAM IP address in your browser to view the real-time AI object detection feed.
   - When a person is recognized, the camera notifies the main ESP32, the OLED HUD updates, and an SMS alert is dispatched.

---

## 🌐 REST API Documentation

The main ESP32 runs an asynchronous HTTP server providing a REST API for remote integration:

| Method | Endpoint | Query / Body Params | Description |
| :--- | :--- | :--- | :--- |
| `GET` | `/` | — | Serves the responsive web control dashboard. |
| `GET` | `/cmd` | `?go=forward` / `backward` / `left` / `right`<br>`?pose=stand` / `rest`<br>`?stop=1`<br>`?motor=X&value=Y` | Immediate locomotion and pose control commands. |
| `POST` | `/api/command` | JSON: `{"command": "forward"}` | JSON-based remote locomotion command endpoint. |
| `GET` | `/api/detect` | `?person=<count>` | Webhook called by ESP32-CAM when humans are detected. |
| `GET` | `/api/status` | — | Returns JSON status (command, IP addresses, network state). |
| `GET` | `/api/logs` | — | Returns the latest 20 system log messages in JSON format. |
| `GET` | `/api/wifi/scan` | — | Scans and lists available local Wi-Fi networks. |
| `POST` | `/api/wifi/connect`| `ssid`, `password` | Dynamic runtime Wi-Fi station provisioning. |

---

## 🗺️ Future Roadmap

- [ ] **12-DOF Upgrade:** Expand to 3-DOF per leg for full omnidirectional Inverse Kinematics (IK).
- [ ] **Obstacle Avoidance:** Integrate VL53L0X ToF laser distance sensors or ultrasonic sensor.
- [ ] **Edge AI On-Chip Inference:** Port YOLO / TinyML directly to ESP32-S3 for standalone on-device neural processing without a web browser intermediary.
- [ ] **SLAM & Mapping:** 2D LiDAR integration for indoor autonomous navigation.
- [ ] **Voice Control:** Cloud/offline voice recognition integration for verbal voice commands.

---

## 🤝 Contributing

Contributions, issues, and feature requests are always welcome!
1. Fork the Project (`https://github.com/Anik-tB/ROBODOG/fork`).
2. Create your Feature Branch (`git checkout -b feature/NewFeature`).
3. Commit your Changes (`git commit -m 'Add NewFeature'`).
4. Push to the Branch (`git push origin feature/NewFeature`).
5. Open a Pull Request.

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](AITHINKERCAM/ObjectDetection_ESP32cam-main/LICENSE) file for details.

---

<div align="center">

Developed with ❤️ for Robotics, Embedded AI, and Open-Source Innovation.

**⭐ Star this repository if you find it helpful!**

</div>
