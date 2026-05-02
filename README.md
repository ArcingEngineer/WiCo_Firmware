<div align="center">

<img src="https://raw.githubusercontent.com/FortAwesome/Font-Awesome/6.x/svgs/solid/wifi.svg" width="64" height="64" alt="WiCo Logo" style="filter: invert(40%) sepia(100%) saturate(400%) hue-rotate(180deg);">

# WiCo – Wireless Controller

**A zero-configuration Wi-Fi relay controller built for the ESP-01 / ESP-01S — with a built-in browser dashboard.**

[![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Target](https://img.shields.io/badge/Target-ESP--01%20%2F%20ESP--01S-FF6900?logo=espressif&logoColor=white)](https://www.espressif.com/en/products/socs/esp8266)
[![Platform](https://img.shields.io/badge/Compatible-ESP8266-555555?logo=espressif&logoColor=white)](https://www.espressif.com/en/products/socs/esp8266)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Version](https://img.shields.io/badge/Version-1.0-brightgreen.svg)]()

---

*Designed for the tiny **ESP-01 / ESP-01S** — control devices from any phone or browser, no app, no cloud.*

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Prototype / POC Hardware](#-prototype--poc-hardware)
- [System Architecture](#-system-architecture)
- [Hardware Requirements](#-hardware-requirements)
- [Pin Mapping](#-pin-mapping)
- [Getting Started](#-getting-started)
- [Usage](#-usage)
  - [First Boot — Master Mode](#first-boot--master-mode)
  - [Normal Operation — Slave Mode](#normal-operation--slave-mode)
  - [Switching Modes](#switching-modes)
- [Web Interface](#-web-interface)
- [API Reference](#-api-reference)
- [Project Structure](#-project-structure)
- [Debug Mode](#-debug-mode)
- [Contributing](#-contributing)
- [License](#-license)

---

## 🌐 Overview

**WiCo** (Wireless Controller) is an open-source firmware primarily designed for the ultra-compact **ESP-01 / ESP-01S** module — the most popular and affordable member of the ESP8266 family. It turns this tiny $1 board into a self-hosted wireless device controller with a mobile-friendly web dashboard. Control your lights, fans, plugs, or any relay-driven load from any phone or browser — no app, no cloud, no monthly subscription.

The firmware features a clever **dual-mode design**: on first boot the ESP-01 broadcasts its own Wi-Fi hotspot so you can enter your home network credentials. After saving, it reboots and joins your network, serving the control dashboard locally. A single hardware button lets you switch between modes at any time.

> 🧩 While designed and tested on the **ESP-01 / ESP-01S**, WiCo is compatible with virtually any ESP8266-based board (NodeMCU, Wemos D1 Mini, ESP-12E/F, etc.) — see [Hardware Requirements](#-hardware-requirements) for the full list.

---

## ✨ Features

| Feature | Details |
|---|---|
| 🔌 **8-channel control** | Toggle up to 8 GPIO-connected devices independently |
| 📱 **No app required** | Pure browser-based web UI, works on any device |
| 💾 **Persistent credentials** | Wi-Fi credentials stored safely in EEPROM |
| 🔄 **Dual operating modes** | Master (AP setup) ↔ Slave (STA control) |
| 🔘 **Hardware mode switch** | Hold the RX pin button for 3 seconds to switch modes |
| 🌐 **Self-hosted** | No cloud dependency — all data stays on your LAN |
| ♻️ **Auto-fallback** | Falls back to Master Mode if Wi-Fi connection fails |
| 🐛 **Debug toggle** | Enable/disable serial debug output with one `#define` |
| ⚡ **Lightweight** | Minimal footprint, stores HTML pages in PROGMEM flash |
| 📊 **Live status polling** | Web dashboard auto-refreshes device states every 3 seconds |

---

## 📸 Prototype / POC Hardware

> The photo below shows the **working proof-of-concept** built using an **ESP-01S** module with an optocoupler relay module.

![WiCo Prototype Hardware](docs/prototype.jpg)

---

## 🏗 System Architecture

![WiCo System Architecture](docs/architecture.png)

WiCo operates in two distinct modes:

### 🔴 Master Mode (Access Point)
The ESP-01/ESP-01S creates its own Wi-Fi access point (`ESP_MASTER_SETUP`). Connect your phone to this network and navigate to `192.168.4.1` to enter your home Wi-Fi credentials. Once saved, the device restarts in Slave Mode.

### 🟢 Slave Mode (Station)
The ESP-01/ESP-01S joins your home Wi-Fi as a standard station. Any device on the same network can open the control dashboard by navigating to the module's local IP address. The dashboard shows all 8 virtual device slots with real-time ON/OFF status.

---

## 🛒 Hardware Requirements

### ✅ Primary Target — ESP-01 / ESP-01S

| Component | Details |
|---|---|
| **Module** | **ESP-01** or **ESP-01S** (ESP8266 with 1 MB / 1 MB flash) |
| **Power** | **3.3 V regulated** — do NOT connect directly to 5 V |
| **Programmer** | USB-to-Serial adapter (CH340 / CP2102 / FT232) with 3.3 V I/O |
| **Relay Module** | Single or dual-channel 3.3 V / 5 V relay with optocoupler isolation |
| **Mode Button** | Momentary push-button between **TX (GPIO1 / RX pin)** and GND |
| **Boot resistors** | GPIO 0 → 10 kΩ pull-up to 3.3 V for normal boot |

> 💡 **ESP-01 vs ESP-01S:** The ESP-01S is the recommended variant — it has a blue LED on GPIO 2 (instead of red), lower standby current, and a more reliable power rail. Both are 100 % firmware-compatible.

### 🔄 Compatible Boards

Any ESP8266 board works with minor pin adjustments:

| Board | Extra GPIOs | Notes |
|---|---|---|
| **NodeMCU v1 / v2 / v3** | GPIO 0, 4, 5, 12, 13, 14, 15 | Built-in USB, easiest to flash |
| **Wemos D1 Mini** | GPIO 0, 4, 5, 12, 13, 14, 15 | Compact, shield ecosystem |
| **ESP-12E / ESP-12F** | GPIO 0, 4, 5, 12, 13, 14, 15, 16 | Bare module, needs breakout |
| **ESP-07** | GPIO 0, 4, 5, 12, 13, 14 | Has external antenna connector |
| **ESP-01 / ESP-01S** ⭐ | GPIO 0, 2 | **Primary target** — ultra compact |

---

## 📍 Pin Mapping

### ESP-01 / ESP-01S (Primary)

The ESP-01/ESP-01S exposes only **2 usable GPIOs**, so WiCo uses both for relay control:

| Device ID | GPIO Pin | ESP-01 Physical Pin | Default Name | Notes |
|:---------:|:--------:|:-------------------:|:------------:|:------|
| 1 | **GPIO 0** | Pin 5 | Device 1 | Pull-up to 3.3 V; also used for flash mode |
| 2 | **GPIO 2** (LED_BUILTIN) | Pin 8 | Device 2 | Built-in LED; active-LOW |
| **Mode Btn** | **GPIO 3 (RX)** | Pin 7 | Hold 3s | Shared with serial RX — available after boot |

> ⚠️ **Boot Caution:** On ESP-01/ESP-01S, **GPIO 0 must be HIGH** (or floating with pull-up) at power-on for normal boot. Pull it LOW only to enter flash mode. **GPIO 2 must also be HIGH** at boot (it has an internal pull-up). Always use optocoupler-isolated relay modules to avoid back-EMF issues on these sensitive pins.

### Other ESP8266 Boards (Compatible)

For boards with more GPIO, the firmware uses these additional pins (see `devicePins[]` in `WiCo_Firmware.ino`):

| Device ID | GPIO Pin | NodeMCU / D1 Mini Label | Default Name |
|:---------:|:--------:|:-----------------------:|:------------:|
| 1 | GPIO 0 | `D3` | Main Light |
| 2 | GPIO 2 (LED_BUILTIN) | `D4` | Fan |
| 3 | GPIO 4 | `D2` | Plug 1 |
| 4 | GPIO 5 | `D1` | Plug 2 |
| 5 | GPIO 12 | `D6` | Heater |
| 6 | GPIO 13 | `D7` | Pump |
| 7 | GPIO 14 | `D5` | Aux 1 |
| 8 | GPIO 15 | `D8` | Aux 2 |
| **Mode Btn** | **GPIO 3** | **RX** | Hold 3s to swap mode |

---

## 🚀 Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (1.8.x or 2.x)
- ESP8266 board package installed via Boards Manager
- **For ESP-01/ESP-01S**: USB-to-Serial adapter (CH340G / CP2102 / FT232RL) with **3.3 V** I/O level

### Install ESP8266 Board Support

1. Open Arduino IDE → **File** → **Preferences**
2. Add this URL to *Additional Boards Manager URLs*:
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. Go to **Tools** → **Board** → **Boards Manager**, search for `esp8266`, and install it.

### Wiring the ESP-01/ESP-01S for Flashing

The ESP-01/ESP-01S has no built-in USB port. You need a USB-to-Serial adapter and must put the module into **Program Mode** before flashing:

| ESP-01 Pin | USB-TTL Adapter | Note |
|:----------:|:---------------:|:-----|
| VCC | 3.3 V | **Never use 5 V** |
| GND | GND | |
| TX | RX | |
| RX | TX | |
| CH_PD (EN) | 3.3 V via 10 kΩ | Always pulled high |
| **GPIO 0** | **GND** | **Pull LOW to enter Program Mode** |
| GPIO 2 | — | Leave floating or pull HIGH |

> 💡 After flashing, disconnect GPIO 0 from GND and power-cycle the module to boot normally.

### Flash the Firmware

1. **Clone** this repository:
   ```bash
   git clone https://github.com/your-username/WiCo_Firmware.git
   cd WiCo_Firmware
   ```
2. **Open** `WiCo_Firmware.ino` in Arduino IDE.
3. **Select your board**:
   - **ESP-01 / ESP-01S** → `Tools` → `Board` → `Generic ESP8266 Module`
   - NodeMCU v1/v2/v3 → `Tools` → `Board` → `NodeMCU 1.0 (ESP-12E Module)`
   - Wemos D1 Mini → `Tools` → `Board` → `LOLIN(Wemos) D1 Mini`
4. **Recommended settings for ESP-01/ESP-01S**:
   - Flash Size: `1M (256K SPIFFS)` or `1M (no SPIFFS)` for ESP-01S
   - Upload Speed: `115200`
   - Reset Method: `nodemcu` or `ck`
5. **Connect** your USB-to-Serial adapter and select the correct COM port.
6. **Click Upload** (→). Hold the reset or power-cycle the module with GPIO 0 grounded if upload doesn't start automatically.

> 🔴 **For other boards** (NodeMCU, D1 Mini, etc.): Simply plug in via USB, select the correct board, and flash normally — no extra wiring needed.

---

## 📖 Usage

### First Boot — Master Mode

On first power-up (with no saved credentials), the device automatically enters **Master Mode**.

1. On your phone or laptop, connect to the Wi-Fi network:
   - **SSID:** `ESP_MASTER_SETUP`
   - **Password:** `12345678`
2. Open a browser and navigate to **`http://192.168.4.1`**
3. Enter your home Wi-Fi **SSID** and **Password**, then tap **Save Credentials**.
4. The device will reboot and join your home network.

### Normal Operation — Slave Mode

1. Find the ESP's IP address (check your router's DHCP client list, or via the Serial Monitor at 115200 baud).
2. On any device connected to the same Wi-Fi, navigate to:
   ```
   http://<ESP_IP_ADDRESS>
   ```
3. The **WiCo Link Dashboard** will load — use the `ON` / `OFF` buttons to control your devices.

### Switching Modes

Hold the **mode button** (RX pin connected to GND) for **3 seconds**:
- In **Slave Mode** → switches to **Master Mode** (useful to change Wi-Fi credentials)
- In **Master Mode** → attempts to switch back to **Slave Mode** (reconnects to saved network)

The button is debounced in firmware: it waits for release before accepting the next press.

---

## 🖥 Web Interface

WiCo ships with two embedded, zero-dependency HTML pages stored in PROGMEM:

### Setup Page (Master Mode) — `wifi_config_html.h`

<div align="center">

| Element | Description |
|---|---|
| 🔵 WiFi icon logo | WiCo branding header |
| 📝 SSID field | Your home network name (max 32 chars) |
| 🔑 Password field | Your home network password (max 64 chars) |
| 💾 Save Credentials button | Posts to `/save`, triggers reboot |

*Clean, card-based form design — works great on mobile.*

</div>

### Control Dashboard (Slave Mode) — `wifi_control_html.h`

<div align="center">

| Element | Description |
|---|---|
| 📊 Device grid | 8 cards, one per GPIO channel |
| 🟢 Status pill | Animated green "ON" or grey "OFF" badge |
| ⚡ ON / OFF buttons | Instantly toggles the relay via REST API |
| 🕐 Last updated timestamp | Shows the time of the last successful status sync |
| 🔄 Auto-poll | Fetches `/status` every 3 seconds automatically |

*Fully responsive — adapts to small mobile screens.*

</div>

---

## 📡 API Reference

The web server runs on port **80** and exposes the following endpoints:

| Method | Endpoint | Description | Parameters |
|:------:|:--------:|:------------|:----------:|
| `GET` | `/` | Serve the main page (Setup or Dashboard based on mode) | — |
| `POST` | `/save` | Save Wi-Fi credentials & restart | `s` = SSID, `p` = password |
| `GET` | `/status` | Get current state of all 8 devices | — |
| `POST` | `/control` | Toggle a specific device | `d` = device ID (1–8), `s` = state (0 or 1) |

### `/status` Response Format

```
1,0,1,0,0,0,1,0
```
A comma-separated string of 8 values — `1` for ON, `0` for OFF, ordered by device ID.

### `/control` Example

```bash
# Turn device 3 ON
curl -X POST http://<ESP_IP>/control -d "d=3&s=1"

# Turn device 3 OFF
curl -X POST http://<ESP_IP>/control -d "d=3&s=0"
```

---

## 📂 Project Structure

```
WiCo_Firmware/
│
├── WiCo_Firmware.ino      # Main firmware — setup, loop, server logic, EEPROM
├── wifi_config_html.h     # Embedded HTML for Wi-Fi setup page (Master Mode)
├── wifi_control_html.h    # Embedded HTML for device control dashboard (Slave Mode)
├── docs/
│   ├── architecture.png   # System architecture diagram
│   └── prototype.jpg      # ESP-01S POC hardware photo
└── README.md              # This file
```

### Key Source Sections

| Section | Location | Description |
|---|---|---|
| Debug macros | `WiCo_Firmware.ino:1–13` | Conditional serial logging |
| EEPROM helpers | `WiCo_Firmware.ino:36–50` | Save/load 32-byte SSID + 64-byte password |
| HTTP handlers | `WiCo_Firmware.ino:52–94` | REST API endpoint definitions |
| Master Mode setup | `WiCo_Firmware.ino:96–105` | Creates `ESP_MASTER_SETUP` AP |
| Slave Mode setup | `WiCo_Firmware.ino:107–137` | Joins home Wi-Fi; falls back to Master if it fails |
| Mode switch logic | `WiCo_Firmware.ino:155–178` | 3s button hold detection with WDT-safe `yield()` |

---

## 🐛 Debug Mode

Serial debug output is **enabled by default**. Connect via serial monitor at `115200` baud to see:

```
Connecting to MyHomeWifi......
Connected!
IP: 192.168.1.105
```

To **disable** all debug output for production (saves flash & RAM), comment out or remove line 1:

```cpp
// #define DEBUG  // <-- Comment this out to disable ALL debug output
```

This will compile out all `DEBUG_PRINT` and `DEBUG_PRINTLN` calls with zero runtime cost.

---

## 🤝 Contributing

Contributions are welcome! Here are some ideas for improvements:

- [ ] mDNS support (`wico.local` hostname)
- [ ] Password-protected control dashboard
- [ ] OTA (Over-the-Air) firmware updates
- [ ] Per-device name customization via web UI
- [ ] MQTT integration for smart home platforms (Home Assistant, etc.)
- [ ] Timer/schedule support for automated switching

Please open an issue first to discuss what you'd like to change, then submit a pull request.

---

## 📄 License

This project is released under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">

Made with ❤️ for the ESP8266 community

*WiCo v1.0 — Wireless Control, Simplified.*

</div>
