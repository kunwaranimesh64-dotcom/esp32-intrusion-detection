#define BLYNK_TEMPLATE_ID "TMPL6oRL_Chzo"
#define BLYNK_TEMPLATE_NAME "Smart Intrusion Detector"
#define BLYNK_AUTH_TOKEN "MQ6NCqSendgbfjjKSND48CfIgcJuAECo"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Antonio-NTFiber";
char pass[] = "*****";

#define PIR_PIN 18
#define IR_PIN 17

BlynkTimer timer;

bool previousPIR = false;
bool detectionWindow = false;
bool intrusionDetected = false;

unsigned long windowStart = 0;
const unsigned long WINDOW_TIME = 5000;

int intrusionCount = 0;

void sendData() {

  int pir = digitalRead(PIR_PIN);

  // Typical IR module: LOW means object detected
  int ir = (digitalRead(IR_PIN) == LOW) ? 1 : 0;

  Blynk.virtualWrite(V0, pir);
  Blynk.virtualWrite(V1, ir);
  Blynk.virtualWrite(V2, intrusionDetected);
  Blynk.virtualWrite(V3, intrusionCount);

  if (intrusionDetected) {
    Blynk.virtualWrite(V4, "SUSPECTED INTRUSION");
  }
  else {
    Blynk.virtualWrite(V4, "MONITORING");
  }
}

void checkSensors() {

  bool pir = digitalRead(PIR_PIN) == HIGH;
  bool ir = digitalRead(IR_PIN) == LOW;

  // Start detection window on new PIR movement
  if (pir && !previousPIR && !detectionWindow) {

    detectionWindow = true;
    intrusionDetected = false;
    windowStart = millis();

    Serial.println("PIR: Movement detected");
    Serial.println("Checking IR for 5 seconds...");
  }

  previousPIR = pir;

  // Check IR within detection window
  if (detectionWindow && ir && !intrusionDetected) {

    intrusionDetected = true;
    intrusionCount++;

    Serial.println("SUSPECTED INTRUSION!");

    Blynk.logEvent(
      "intrusion_detected",
      "PIR movement followed by IR object detection"
    );
  }

  // End detection window
  if (detectionWindow &&
      millis() - windowStart >= WINDOW_TIME) {

    detectionWindow = false;

    if (!intrusionDetected) {
      Serial.println("No combined detection");
    }
  }

  if (intrusionDetected && !pir && !ir) {
    // Clear alert when both sensors become inactive
    intrusionDetected = false;
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  Serial.println("Smart Intrusion Detector Starting");

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  timer.setInterval(100L, checkSensors);
  timer.setInterval(1000L, sendData);

  Serial.println("System Ready");
}

void loop() {

  Blynk.run();
  timer.run();
}
