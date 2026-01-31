/**
 * Smart Fridge Door Alarm - Arduino Version
 * 
 * A simple but effective device that saves energy and prevents food spoilage.
 * The alarm sounds if your fridge door is left open for too long.
 * 
 * Author: Francis Masanja
 * Email: masanjafrancis5@gmail.com
 * Username: francis-masanja
 * 
 * Version: 1.0
 * Date: 2024
 */

// Pin definitions
#define REED_SWITCH_PIN 2        // Pin connected to reed switch (door sensor)
#define BUZZER_PIN 3             // Pin connected to buzzer
#define LED_PIN 4                // Pin connected to LED indicator

// Configuration
#define DOOR_OPEN_THRESHOLD_MS 10000   // Time in ms before alarm triggers (10 seconds)
#define ALARM_DURATION_MS 5000         // Duration of alarm in ms (5 seconds)

// State variables
bool doorOpen = false;
bool alarmActive = false;
unsigned long doorOpenTime = 0;
unsigned long alarmStartTime = 0;

/**
 * Setup function - runs once at startup
 */
void setup() {
    // Initialize pins
    pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    
    // Initial state - LED off, buzzer off
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    
    // Start serial communication for debugging
    Serial.begin(9600);
    Serial.println(F("Smart Fridge Door Alarm Started"));
    Serial.println(F("Author: Francis Masanja"));
    Serial.println(F("Email: masanjafrancis5@gmail.com"));
    Serial.println(F("Username: francis-masanja"));
}

/**
 * Main loop - runs continuously
 */
void loop() {
    // Read current door state (LOW means door is closed with magnet close)
    bool currentDoorState = digitalRead(REED_SWITCH_PIN);
    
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
        }
        
        // Sound alarm if active
        if (alarmActive) {
            // Play alarm sound (tone)
            tone(BUZZER_PIN, 1000);  // 1000 Hz tone
            
            // Check if alarm duration has passed
            if (millis() - alarmStartTime >= ALARM_DURATION_MS) {
                // Stop alarm but keep checking
                noTone(BUZZER_PIN);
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
            noTone(BUZZER_PIN);  // Stop any ongoing alarm
            digitalWrite(LED_PIN, LOW);
            Serial.println(F("Door closed"));
        }
    }
    
    // Small delay for stability
    delay(50);
}

