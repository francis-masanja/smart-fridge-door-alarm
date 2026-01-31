# 🥶 Smart Fridge Door Alarm

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **License**: MIT License

![Arduino](https://img.shields.io/badge/Arduino-Uno-blue)
![ESP32](https://img.shields.io/badge/ESP32-WiFi-blue)
![Version](https://img.shields.io/badge/Version-1.0-green)

## Features

- **🚪 Door Open Detection** - Detects when the fridge door is open using a reed switch
- **⏰ Time-Based Alarm** - Triggers an alarm if the door remains open beyond a configurable time
- **⚡ Energy Saving** - Prevents energy waste by alerting users to close the door
- **🍎 Food Preservation** - Helps maintain proper temperature to prevent food spoilage
- **📡 WiFi Notifications (ESP32)** - Optional remote alerts via WiFi

## Tech Stack

| Version | Components |
|---------|------------|
| **Arduino** | Arduino Uno/Nano, Reed Switch, Buzzer, LED |
| **ESP32** | ESP32, Reed Switch, Buzzer, LED, WiFi |

## 📁 Project Structure

```
smart-fridge-door-alarm/
├── README.md
├── TODO.md
├── .gitattributes
├── LICENSE
├── src/
│   ├── Arduino/
│   │   └── fridge-alarm.ino      # Arduino firmware
│   └── ESP/
│       ├── main.cpp              # ESP32 firmware (PlatformIO)
│       └── platformio.ini        # PlatformIO configuration
└── docs/
    ├── Arduino/
    │   ├── wiring-diagram.md     # Arduino wiring guide
    │   └── user-guide.md         # Arduino user manual
    └── ESP/
        ├── wiring-diagram.md     # ESP32 wiring guide
        ├── user-guide.md         # ESP32 user manual
        └── alert-config.md       # WiFi alert configuration
```

## 🛠️ Hardware Requirements

| Component | Quantity | Notes |
|-----------|----------|-------|
| Reed Switch | 1 | Door detection sensor |
| Buzzer | 1 | Audio alarm (active piezo) |
| LED | 1 | Visual indicator (any color) |
| Resistor | 1 | 220Ω for LED |
| Jumper Wires | 10+ | |
| Breadboard | 1 | Prototyping |

### Arduino Version
- Arduino Uno or Nano

### ESP32 Version
- ESP32 DevKit V1
- Optional: Push buttons for configuration

## 🚀 Quick Start

### Arduino Version

1. **Open in Arduino IDE**
   - Open `src/Arduino/fridge-alarm.ino`
   - Select board (Uno/Nano)
   - Upload sketch

2. **Wiring**
   Connect components according to docs/Arduino/wiring-diagram.md

3. **Configuration**
   Adjust `DOOR_OPEN_THRESHOLD_MS` for timing sensitivity

### ESP32 Version (WiFi Enabled)

1. **Clone and Setup**
   ```bash
   cd smart-fridge-door-alarm
   code .
   ```

2. **Configure WiFi** (optional)
   Edit `src/ESP/main.cpp`:
   ```cpp
   #define WIFI_SSID "your_wifi_ssid"
   #define WIFI_PASSWORD "your_wifi_password"
   ```

3. **Build and Upload**
   - Open in VSCode with PlatformIO
   - Click "Build" (✓)
   - Click "Upload" (→)

4. **Web Interface**
   - Find ESP32 IP from serial monitor
   - Open `http://<IP_ADDRESS>/` for status and configuration

## 📖 Documentation

| Document | Description |
|----------|-------------|
| [Arduino Wiring](docs/Arduino/wiring-diagram.md) | Arduino pin connections |
| [Arduino User Guide](docs/Arduino/user-guide.md) | Complete Arduino manual |
| [ESP32 Wiring](docs/ESP/wiring-diagram.md) | ESP32 pin connections |
| [ESP32 User Guide](docs/ESP/user-guide.md) | Complete ESP32 manual |
| [Alert Configuration](docs/ESP/alert-config.md) | WiFi alert settings |

## ⚙️ Configuration

### Arduino Version

```cpp
#define DOOR_OPEN_THRESHOLD_MS 10000  // 10 seconds before alarm
#define ALARM_DURATION_MS 5000        // 5 seconds alarm duration
```

### ESP32 Version

```cpp
#define DOOR_OPEN_THRESHOLD_MS 15000  // 15 seconds before alarm
#define ALARM_DURATION_MS 5000        // 5 seconds alarm duration
#define ENABLE_WIFI_ALERTS true       // Enable WiFi notifications
```

## 🔔 Alert Modes

| Mode | Arduino | ESP32 |
|------|---------|-------|
| **Buzzer** | ✓ | ✓ |
| **LED Visual** | ✓ | ✓ |
| **Serial Monitor** | ✓ | ✓ |
| **WiFi Push** | ✗ | ✓ |
| **Web Dashboard** | ✗ | ✓ |

## 🐛 Troubleshooting

| Issue | Solution |
|-------|----------|
| No alarm sound | Check buzzer polarity, verify pin connection |
| False alarms | Increase `DOOR_OPEN_THRESHOLD_MS` |
| Reed switch not detecting | Check magnet alignment, test with multimeter |
| ESP32 WiFi issues | Verify credentials, check router compatibility |

## 📝 License

MIT License - Feel free to modify and share!

Copyright (c) 2024 Francis Masanja

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## 🤝 Contributing

1. Fork the repository
2. Create feature branch (`git checkout -b feature/improvement`)
3. Commit changes (`git commit -am 'Add improvement'`)
4. Push to branch (`git push origin feature/improvement`)
5. Open Pull Request

## 📧 Support

For issues and questions:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: [@francis-masanja](https://github.com/francis-masanja)

---

Made with ❤️ by Francis Masanja
