# ESP32 Wiring Diagram

## Pin Connections

| Component | ESP32 Pin | Notes |
|-----------|-----------|-------|
| Reed Switch | Pin 4 | INPUT_PULLUP |
| Buzzer | Pin 5 | PWM capable |
| LED | Pin 18 | With 220Ω resistor |
| Reset Button | Pin 19 | Optional, INPUT_PULLUP |
| GND | GND | Ground connection |
| 3.3V | 3.3V | Power for sensors |

## Circuit Diagram

```
        ESP32 DevKit V1
        ┌─────────────────┐
        │                 │
        │   ○ USB Micro   │
        │                 │
        │    ┌───────┐    │
        │    │  EN   │    │
        │    └───────┘    │
        │                 │
        │  ○ ○ ○ ○ ○ ○ ○ │ ← Top pins
        │  3V3  GND  GPIO│
        │  3V3  GND   26  │
        │  22   19    21  │ ← Pin 19: Reset Button
        │  23   18    17  │ ← Pin 18: LED
        │  5    4     16  │ ← Pin 4: Reed Switch
        │  0    2     15  │
        │  4    13    12  │
        │                 │
        │  ○ ○ ○ ○ ○ ○ ○ │ ← Bottom pins
        │  34  35  36  39 │
        │  32  33  25  26 │
        │  27  14  23  22 │
        │                 │
        └─────────────────┘
```

## Detailed Connections

### Reed Switch (Door Sensor)
- Connect one terminal to Pin 4
- Connect other terminal to GND
- Use internal pull-up resistor (INPUT_PULLUP)

### Buzzer (Alarm)
- Connect positive to Pin 5
- Connect negative to GND
- Use PWM for tone generation

### LED Indicator
- Connect anode to Pin 18
- Connect cathode through 220Ω resistor to GND

### Reset Button (Optional)
- Connect one terminal to Pin 19
- Connect other terminal to GND
- Press to silence alarm and reset

## WiFi Antenna
- Position ESP32 with antenna away from metal objects
- Keep clear of large fridge body for best signal

## Power Considerations
- Use 5V USB power supply (minimum 500mA)
- 3.3V logic level - do not connect 5V signals
- Consider external 5V supply for reliable operation

## Suggested Breadboard Layout

```
    ┌─────────────────────────────────────┐
    │  ESP32 DevKit V1                    │
    │                                     │
    │  [ ] 3.3V   [ ] GND  [ ] GPIO 4 ────┼─── Reed Switch ─── GND
    │  [ ] 5V     [ ] GND  [ ] GPIO 5 ────┼─── Buzzer (+) ──── GND
    │  [ ] GPIO 18 ───────────────────────┼─── LED (+) ────── 220Ω ── GND
    │  [ ] GPIO 19 ───────────────────────┼─── Button ─────── GND
    │                                     │
    └─────────────────────────────────────┘
```

## Installation Tips
1. Mount reed switch on fridge frame (stationary part)
2. Attach magnet to fridge door (moving part)
3. Align magnet within 5mm of reed switch when closed
4. Keep ESP32 away from heat sources inside fridge
5. Use cable ties to secure wiring

