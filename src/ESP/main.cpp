/**
 * Smart Fridge Door Alarm - ESP32 Version (WiFi Enabled)
 * 
 * A simple but effective device that saves energy and prevents food spoilage.
 * The alarm sounds if your fridge door is left open for too long.
 * Includes WiFi connectivity for remote alerts and web interface.
 * 
 * Author: Francis Masanja
 * Email: masanjafrancis5@gmail.com
 * Username: francis-masanja
 * 
 * Version: 1.0
 * Date: 2024
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

// Pin definitions
#define REED_SWITCH_PIN 4        // Pin connected to reed switch (door sensor)
#define BUZZER_PIN 5             // Pin connected to buzzer
#define LED_PIN 18               // Pin connected to LED indicator
#define BUTTON_PIN 19            // Pin connected to reset button (optional)

// WiFi Configuration - UPDATE THESE VALUES
const char* wifi_ssid = "your_wifi_ssid";
const char* wifi_password = "your_wifi_password";

// Enable WiFi features
#define ENABLE_WIFI_ALERTS true
#define ENABLE_WEB_SERVER true

// Configuration
#define DOOR_OPEN_THRESHOLD_MS 15000   // Time in ms before alarm triggers (15 seconds)
#define ALARM_DURATION_MS 5000         // Duration of alarm in ms (5 seconds)

// State variables
bool doorOpen = false;
bool alarmActive = false;
unsigned long doorOpenTime = 0;
unsigned long alarmStartTime = 0;

// Web server on port 80
WebServer server(80);

// JSON document for API responses
StaticJsonDocument<256> jsonDoc;

/**
 * HTML content for the web dashboard
 */
const char* dashboardHTML = R"HTML(
<!DOCTYPE HTML><html>
<head>
    <title>Smart Fridge Door Alarm</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background-color: #f5f5f5; }
        .container { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }
        h1 { color: #333; text-align: center; }
        .status { padding: 15px; margin: 10px 0; border-radius: 5px; text-align: center; font-size: 18px; }
        .status.closed { background-color: #d4edda; color: #155724; }
        .status.open { background-color: #fff3cd; color: #856404; }
        .status.alarm { background-color: #f8d7da; color: #721c24; }
        .info { background: #e9ecef; padding: 15px; border-radius: 5px; margin: 10px 0; }
        .info p { margin: 5px 0; }
        .refresh { text-align: center; margin-top: 20px; }
        .refresh button { padding: 10px 20px; font-size: 16px; cursor: pointer; }
    </style>
</head>
<body>
    <div class="container">
        <h1>🥶 Smart Fridge Door Alarm</h1>
        <div class="info">
            <p><strong>Author:</strong> Francis Masanja</p>
            <p><strong>Email:</strong> masanjafrancis5@gmail.com</p>
        </div>
        <div id="status" class="status closed">Checking...</div>
        <div class="info">
            <p>Door Status: <span id="doorStatus">-</span></p>
            <p>Open Duration: <span id="openDuration">-</span></p>
            <p>Alarm Status: <span id="alarmStatus">-</span></p>
            <p>Uptime: <span id="uptime">-</span></p>
        </div>
        <div class="refresh">
            <button onclick="location.reload()">Refresh Status</button>
        </div>
    </div>
    <script>
        function updateStatus() {
            fetch('/api/status').then(response => response.json()).then(data => {
                const statusEl = document.getElementById('status');
                statusEl.className = 'status ' + data.doorStatus;
                statusEl.textContent = data.statusMessage;
                document.getElementById('doorStatus').textContent = data.doorOpen ? 'OPEN' : 'CLOSED';
                document.getElementById('openDuration').textContent = data.openDuration;
                document.getElementById('alarmStatus').textContent = data.alarmActive ? 'ACTIVE' : 'INACTIVE';
                document.getElementById('uptime').textContent = data.uptime;
            });
        }
        setInterval(updateStatus, 2000);
        updateStatus();
    </script>
</body>
</html>
)HTML";

/**
 * Handle root URL - show dashboard
 */
void handleRoot() {
    server.send(200, "text/html", dashboardHTML);
}

/**
 * Handle API status request
 */
void handleApiStatus() {
    jsonDoc.clear();
    
    unsigned long currentMillis = millis();
    unsigned long uptimeSeconds = currentMillis / 1000;
    unsigned long openDuration = doorOpen ? (currentMillis - doorOpenTime) : 0;
    
    jsonDoc["doorOpen"] = doorOpen;
    jsonDoc["alarmActive"] = alarmActive;
    jsonDoc["doorStatus"] = doorOpen ? (alarmActive ? "alarm" : "open") : "closed";
    jsonDoc["statusMessage"] = doorOpen ? 
        (alarmActive ? "🚨 ALARM: Door open too long!" : "⚠️ Door is open") : 
        "✅ Door is closed";
    jsonDoc["openDuration"] = String(openDuration / 1000) + " seconds";
    jsonDoc["uptime"] = String(uptimeSeconds / 3600) + "h " + 
                       String((uptimeSeconds % 3600) / 60) + "m " + 
                       String(uptimeSeconds % 60) + "s";
    
    String response;
    serializeJson(jsonDoc, response);
    server.send(200, "application/json", response);
}

/**
 * Handle API reset request
 */
void handleApiReset() {
    doorOpen = false;
    alarmActive = false;
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    
    jsonDoc.clear();
    jsonDoc["success"] = true;
    jsonDoc["message"] = "Alarm reset successfully";
    
    String response;
    serializeJson(jsonDoc, response);
    server.send(200, "application/json", response);
}

/**
 * Setup function - runs once at startup
 */
void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    Serial.println(F("==================================="));
    Serial.println(F("Smart Fridge Door Alarm - ESP32"));
    Serial.println(F("==================================="));
    Serial.println(F("Author: Francis Masanja"));
    Serial.println(F("Email: masanjafrancis5@gmail.com"));
    Serial.println(F("Username: francis-masanja"));
    Serial.println(F("==================================="));
    
    // Initialize pins
    pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    // Initial state - LED off, buzzer off
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    
    // Connect to WiFi
    if (ENABLE_WIFI_ALERTS || ENABLE_WEB_SERVER) {
        Serial.print(F("Connecting to WiFi"));
        WiFi.begin(wifi_ssid, wifi_password);
        
        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 30) {
            delay(500);
            Serial.print(F("."));
            attempts++;
        }
        
        if (WiFi.status() == WL_CONNECTED) {
            Serial.println();
            Serial.println(F("WiFi connected!"));
            Serial.print(F("IP address: "));
            Serial.println(WiFi.localIP());
            
            // Setup web server routes
            if (ENABLE_WEB_SERVER) {
                server.on("/", handleRoot);
                server.on("/api/status", handleApiStatus);
                server.on("/api/reset", handleApiReset);
                server.begin();
                Serial.println(F("Web server started!"));
                Serial.print(F("Open http://"));
                Serial.print(WiFi.localIP());
                Serial.println(F(" in your browser"));
            }
        } else {
            Serial.println();
            Serial.println(F("WiFi connection failed!"));
            Serial.println(F("Running in offline mode..."));
        }
    }
    
    Serial.println(F("Smart Fridge Door Alarm Ready!"));
}

/**
 * Main loop - runs continuously
 */
void loop() {
    // Handle web server requests
    if (ENABLE_WEB_SERVER && WiFi.status() == WL_CONNECTED) {
        server.handleClient();
    }
    
    // Read current door state (LOW means door is closed)
    bool currentDoorState = digitalRead(REED_SWITCH_PIN);
    
    // Check reset button (optional manual reset)
    if (digitalRead(BUTTON_PIN) == LOW) {
        doorOpen = false;
        alarmActive = false;
        digitalWrite(BUZZER_PIN, LOW);
        digitalWrite(LED_PIN, LOW);
        Serial.println(F("Manual reset button pressed"));
        delay(500);  // Debounce
    }
    
    if (currentDoorState == HIGH) {
        // Door is open
        if (!doorOpen) {
            // Door just opened
            doorOpen = true;
            doorOpenTime = millis();
            Serial.println(F("Door opened!"));
            digitalWrite(LED_PIN, HIGH);  // LED indicates door is open
        }
        
        // Check if door has been open long enough
        if (!alarmActive && (millis() - doorOpenTime >= DOOR_OPEN_THRESHOLD_MS)) {
            // Trigger alarm
            alarmActive = true;
            alarmStartTime = millis();
            Serial.println(F("Door open too long! Alarm triggered!"));
            
            // Visual indicator for alarm
            for (int i = 0; i < 5; i++) {
                digitalWrite(LED_PIN, HIGH);
                delay(200);
                digitalWrite(LED_PIN, LOW);
                delay(200);
            }
            digitalWrite(LED_PIN, HIGH);
        }
        
        // Sound alarm if active
        if (alarmActive) {
            // Play alarm sound (tone) - alternating frequencies
            static unsigned long lastToneChange = 0;
            static bool highTone = true;
            
            if (millis() - lastToneChange > 500) {
                highTone = !highTone;
                if (highTone) {
                    ledcWrite(0, 2000);  // 2000 Hz
                } else {
                    ledcWrite(0, 1500);  // 1500 Hz
                }
                lastToneChange = millis();
            }
            
            // Setup buzzer with PWM
            ledcSetup(0, 2000, 8);
            ledcAttachPin(BUZZER_PIN, 0);
            
            // Check if alarm duration has passed
            if (millis() - alarmStartTime >= ALARM_DURATION_MS) {
                // Stop alarm but keep checking
                ledcWrite(0, 0);
                alarmActive = false;
                Serial.println(F("Alarm ended"));
            }
        }
    } else {
        // Door is closed
        if (doorOpen) {
            // Door just closed
            doorOpen = false;
            alarmActive = false;
            ledcWrite(0, 0);  // Stop any ongoing alarm
            digitalWrite(LED_PIN, LOW);
            Serial.println(F("Door closed"));
        }
    }
    
    // Small delay for stability
    delay(50);
}

