#define BLYNK_TEMPLATE_ID "TMPL3Lj2KUhZT"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "OQMrlR7t5IsXQJx_K6m3BZm69QFYbCZ0"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// WiFi credentials
const char* ssid = "pavithra";
const char* password = "pavi6789";

// Pin definitions
#define ACS712_1  34
#define ACS712_2  35
#define ZMPT101B  32
#define RELAY_PIN 26
#define BUZZER    27

// Variables
float voltage = 0;
float current1 = 0;
float current2 = 0;
float power = 0;
float energy = 0;
float bill = 0;
int theftStatus = 0;

unsigned long lastTime = 0;
const float RATE_PER_KWH = 8.0;

BlynkTimer timer;

float readVoltage() {
  int samples = 500;
  float sum = 0;
  for (int i = 0; i < samples; i++) {
    float val = analogRead(ZMPT101B) - 2048;
    sum += val * val;
    delayMicroseconds(100);
  }
  float rms = sqrt(sum / samples);
  return rms * (230.0 / 1500.0);
}

float readCurrent(int pin) {
  int samples = 500;
  float sum = 0;
  for (int i = 0; i < samples; i++) {
    float val = analogRead(pin) - 2048;
    sum += val * val;
    delayMicroseconds(100);
  }
  float rms = sqrt(sum / samples);
  return rms * (30.0 / 4096.0);
}

void sendToBlynk() {
  voltage = readVoltage();
  current1 = readCurrent(ACS712_1);
  current2 = readCurrent(ACS712_2);

  power = voltage * current2;

  unsigned long now = millis();
  float hours = (now - lastTime) / 3600000.0;
  energy += (power * hours) / 1000.0;
  lastTime = now;

  bill = energy * RATE_PER_KWH;

  float diff = abs(current1 - current2);
  if (diff > 0.2) {
    theftStatus = 1;
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(BUZZER, HIGH);
    Blynk.logEvent("theft_alert", "THEFT DETECTED!");
  } else {
    theftStatus = 0;
    digitalWrite(BUZZER, LOW);
  }

  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current1);
  Blynk.virtualWrite(V2, current2);
  Blynk.virtualWrite(V3, power);
  Blynk.virtualWrite(V4, energy);
  Blynk.virtualWrite(V5, theftStatus);
  Blynk.virtualWrite(V6, bill);

  Serial.print("Voltage: "); Serial.println(voltage);
  Serial.print("Current1: "); Serial.println(current1);
  Serial.print("Current2: "); Serial.println(current2);
  Serial.print("Power: "); Serial.println(power);
  Serial.print("Energy: "); Serial.println(energy);
  Serial.print("Bill: "); Serial.println(bill);
  Serial.print("Theft: "); Serial.println(theftStatus);
  Serial.println("---");
}

BLYNK_WRITE(V7) {
  int relayState = param.asInt();
  digitalWrite(RELAY_PIN, relayState);
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  lastTime = millis();
  timer.setInterval(2000L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();
}