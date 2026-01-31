# ESP32 Alert Configuration

## Overview

The ESP32 version includes WiFi connectivity for remote alerts and a web dashboard for monitoring your fridge door status remotely.

## WiFi Configuration

### Method 1: Edit source code

Edit `src/ESP/main.cpp` and update these values:

```cpp
const char* wifi_ssid = "your_wifi_network_name";
const char* wifi_password = "your_wifi_password";
```

### Method 2: PlatformIO build flags

Add to `platformio.ini`:

```ini
build_flags = 
    -DWIFI_SSID=\"MyNetwork\"
    -DWIFI_PASSWORD=\"MyPassword\"
```

## Web Dashboard

Once connected to WiFi, access the dashboard:

1. Open Serial Monitor (115200 baud)
2. Find the IP address after "Web server started!"
3. Open `http://<IP_ADDRESS>/` in your browser

### Dashboard Features
- Real-time door status
- Open duration timer
- Alarm status indicator
- Manual reset button
- Mobile-responsive design

## API Endpoints

### Get Status
```http
GET /api/status
```

Response:
```json
{
  "doorOpen": true,
  "alarmActive": false,
  "doorStatus": "open",
  "statusMessage": "⚠️ Door is open",
  "openDuration": "5 seconds",
  "uptime": "1h 30m 45s"
}
```

### Reset Alarm
```http
GET /api/reset
```

Response:
```json
{
  "success": true,
  "message": "Alarm reset successfully"
}
```

## Alert Features

### Local Alerts (Always Active)
- **Buzzer**: Audible alarm when door left open too long
- **LED**: Visual status indicator
- **Serial**: Debug output at 115200 baud

### WiFi Alerts (Optional)
- **Web Dashboard**: Monitor status from any device on network
- **API Access**: Integrate with home automation systems
- **Remote Reset**: Silence alarm via web interface

## Configuration Parameters

Edit these values in `src/ESP/main.cpp`:

| Parameter | Default | Description |
|-----------|---------|-------------|
| `DOOR_OPEN_THRESHOLD_MS` | 15000 | Time before alarm (ms) |
| `ALARM_DURATION_MS` | 5000 | How long alarm sounds (ms) |
| `ENABLE_WIFI_ALERTS` | true | Enable WiFi features |
| `ENABLE_WEB_SERVER` | true | Enable web dashboard |

## Home Automation Integration

### Example: Node-RED Flow

```json
[
    {
        "id": "status-check",
        "type": "http request",
        "method": "GET",
        "url": "http://<ESP32_IP>/api/status",
        "x": 100,
        "y": 100
    },
    {
        "id": "alarm-trigger",
        "type": "switch",
        "property": "payload.alarmActive",
        "x": 300,
        "y": 100
    }
]
```

### Example: Home Assistant

Add to `configuration.yaml`:

```yaml
sensor:
  - platform: rest
    name: Fridge Door Status
    resource: http://<ESP32_IP>/api/status
    value_template: '{{ value_json.doorStatus }}'
    json_attributes:
      - doorOpen
      - alarmActive
      - openDuration
```

## Troubleshooting

| Issue | Solution |
|-------|----------|
| WiFi won't connect | Verify SSID and password, check signal strength |
| Web page won't load | Ensure you're on same network, check IP address |
| API not responding | Check firewall settings, verify port 80 is open |
| Slow responses | Reduce polling frequency, check network congestion |

## Security Recommendations

1. **Use WPA2-PSK**: Secure your WiFi network
2. **Network Isolation**: Consider guest network for IoT devices
3. **Firewall**: Block external access to ESP32 IP
4. **Update Passwords**: Change default credentials on your router

## Performance Tips

- Keep ESP32 within 3m of router for best signal
- Avoid placing near microwave ovens or cordless phones
- Use 2.4GHz WiFi (ESP32 doesn't support 5GHz)

