#define BLYNK_TEMPLATE_ID "TMPL6gPBokRPt"
#define BLYNK_TEMPLATE_NAME "Home security"
#define BLYNK_PRINT Serial
#define PIR_PIN 18

#define BLYNK_TEMPLATE_ID "Your_Template_ID"
#define BLYNK_TEMPLATE_NAME "Home Security"
#define BLYNK_AUTH_TOKEN "Your_Auth_Token"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// WiFi 
char ssid[] = "Your_SSID";      
char pass[] = "Your_PASSWORD";          

#define PIR_PIN 13
#define BUZZER_PIN 25

BlynkTimer timer;

bool isArmed = true;
bool motionDetected = false;
unsigned long motionStart = 0;
const unsigned long motionDelay = 1000; 

BLYNK_WRITE(V1) {
  isArmed = param.asInt();
  if (isArmed) {
    Serial.println("✅ System Armed");
  } else {
    Serial.println("🛑 System Disarmed");
    
  }
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  pinMode(PIR_PIN, INPUT);
  
  timer.setInterval(200L, checkMotion); 
  Serial.println("🔒 Home Security System Ready");
}

void loop() {
  Blynk.run();
  timer.run();
}

void checkMotion() {
  int pirState = digitalRead(PIR_PIN);

  if (isArmed && pirState == HIGH) {
    if (!motionDetected) {
      motionStart = millis();
      motionDetected = true;
    }

    if (millis() - motionStart > motionDelay) {
      Serial.println("🚨 Stable Motion Detected!");
      Blynk.logEvent("motion_detected", "⚠️ Movement Detected!");
      digitalWrite(BUZZER_PIN, HIGH);
      delay(3000);
      digitalWrite(BUZZER_PIN, LOW);
      motionDetected = false;
    }

  } else {
    motionDetected = false; /
  }
}

