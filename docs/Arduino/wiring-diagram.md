# Arduino Wiring Diagram

## Pin Connections

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| Reed Switch | Pin 2 | INPUT_PULLUP |
| Buzzer | Pin 3 | Active piezo buzzer |
| LED | Pin 4 | With 220Ω resistor |
| GND | GND | Ground connection |
| 5V | 5V | Power for buzzer |

## Circuit Diagram

```
        Arduino Uno
        ┌─────────────┐
        │             │
        │    ┌───┐    │
        │    │USB│    │
        │    └───┘    │
        │             │
        │      ┌──────┴──────┐
        │      │ 13  ○  GND  │
        │      │ 12  ○  AREF │
        │      │ 11  ○  3.3V │
        │      │ 10  ○  5V   │────────┐
        │      │  9  ○  GND  │        │
        │      │  8  ○  GND  │        │
        │      │  7  ○  VIN  │        │
        │      └─────────────┘        │
        │                             │
        │  ┌─────────────────────┐    │
        │  │  ○ ○ ○ ○ ○ ○ ○ ○  │    │
        │  │ A0 A1 A2 A3 A4 A5  │    │
        │  └─────────────────────┘    │
        │                             │
        │  ┌─────────────────────┐    │
        │  │ 13 12 11 10  9  8   │    │
        │  └─────────────────────┘    │
        │                             │
        └─────────────┬───────────────┘
                      │
           ┌──────────┴──────────┐
           │                     │
           │    Reed Switch      │
           │   (Door Sensor)     │
           │                     │
           │   ○ ○ ○            │
           │   │ │ │            │
           │   │ │ └───── 5V    │
           │   │ └─────── GND   │
           │   └────────── Pin 2│
           │                   │
           │    ○              │
           │    │              │
           │    ○              │
           │  Magnet           │
           │ (on fridge door)  │
           │                   │
           └───────────────────┘
```

## Detailed Connections

### Reed Switch
- Connect one terminal of reed switch to Pin 2
- Connect other terminal to GND
- Mount magnet on fridge door and reed switch on door frame

### Buzzer
- Connect positive (long leg) to Pin 3
- Connect negative (short leg) to GND
- Use active piezo buzzer for best results

### LED
- Connect anode (long leg) to Pin 4
- Connect cathode (short leg) through 220Ω resistor to GND

## Power Supply
- Use USB cable or 9V DC adapter
- Current requirements: ~50mA

## Assembly Tips
1. Use breadboard for prototyping
2. Secure reed switch with hot glue
3. Keep wires away from door hinge
4. Test before permanent installation

