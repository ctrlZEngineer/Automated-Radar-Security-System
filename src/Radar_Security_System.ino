// ==========================================
// STATIC AREA DEFENSE SENTRY CONTROL FIRMWARE
// ==========================================

// --- HARDWARE PIN CONFIGURATION ---
const int RADAR_PIN   = 2;  // Input from RCWL-0516 Microwave Radar Module
const int GREEN_LED   = 4;  // Output for Patrolling Green LEDs (Front Console)
const int RED_LED     = 5;  // Output for Emergency Static Red LEDs
const int BUZZER_PIN  = 6;  // Output for the dual-alarm siren array

// --- DEBOUNCE FILTER VARIABLES ---
int detectionCounter = 0;     // Counts consecutive motion triggers to eliminate glitches
const int triggerThreshold = 8; // Number of positive checks needed to confirm target

void setup() {
  pinMode(RADAR_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Set initial safe system state (Green Patrol ON, Red Alarm OFF)
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  noTone(BUZZER_PIN);
  
  Serial.begin(9600);
  Serial.println("Sentry Radar Status: ONLINE. Monitoring static perimeter...");
}

void loop() {
  int radarRead = digitalRead(RADAR_PIN);
  unsigned long currentMillis = millis();

  // --- SMART MOTION FILTERING ---
  // Smooths out raw radar spikes to prevent accidental glitched alarms
  if (radarRead == HIGH) {
    if (detectionCounter < triggerThreshold) {
      detectionCounter++;
    }
  } else {
    if (detectionCounter > 0) {
      detectionCounter--;
    }
  }

  // ==========================================
  // STATE A: TARGET DETECTED (ALARM ACTIVE)
  // ==========================================
  if (detectionCounter >= triggerThreshold) {
    
    // 1. Console Lights Update
    digitalWrite(GREEN_LED, LOW); // Instantly drop the calm patrol lights
    digitalWrite(RED_LED, HIGH);  // FIXED: Turn Red emergency hazard lights full ON (Static)

    // 2. Audio Siren Output (Alternating high/low alert frequencies)
    if ((currentMillis / 100) % 2 == 0) {
      tone(BUZZER_PIN, 1500); 
    } else {
      tone(BUZZER_PIN, 1000);
    }
    
    Serial.println("ALERT: INTRUDER LOCATED! SYSTEM ARMED.");
  } 
  
  // ==========================================
  // STATE B: PERIMETER CLEAR (PATROLLING)
  // ==========================================
  else {
    // Reset all hardware to a secure, calm monitoring status
    digitalWrite(RED_LED, LOW);    // Kill emergency hazard lights
    digitalWrite(GREEN_LED, HIGH); // Light up front-panel green console solid
    noTone(BUZZER_PIN);            // Silence audio alarm
  }
}
