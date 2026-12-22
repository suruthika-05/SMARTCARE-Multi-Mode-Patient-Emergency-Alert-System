
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>
#include "MAX30105.h"
#include "heartRate.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin connections
#define BUTTON_PIN 4
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

MAX30105 particleSensor;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Nurse station broadcast address
uint8_t nurseAddress[] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Data sent to nurse station
typedef struct {
  int heartRate;
  bool buttonPressed;
} PatientData;

PatientData patientData;

long lastBeat = 0;
float beatsPerMinute = 0;
int beatAvg = 0;
unsigned long lastSendTime = 0;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("SMARTCARE");
  display.println("Patient Unit");
  display.display();

  // MAX30102 setup
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found");
    display.println("Sensor not found");
    display.display();
    while (1);
  }

  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeGreen(0);

  // ESP-NOW setup
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, nurseAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Peer add failed");
  }

  Serial.println("SMARTCARE Patient Unit Ready");
}

void loop() {
  long irValue = particleSensor.getIR();

  // Heart-rate reading
  if (checkForBeat(irValue)) {
    long currentTime = millis();
    long delta = currentTime - lastBeat;
    lastBeat = currentTime;

    if (delta > 0) {
      beatsPerMinute = 60.0 / (delta / 1000.0);

      if (beatsPerMinute > 40 && beatsPerMinute < 200) {
        beatAvg = (int)beatsPerMinute;
      }
    }
  }

  // Push-button reading
  bool buttonState = (digitalRead(BUTTON_PIN) == LOW);

  // Update patient data
  patientData.heartRate = beatAvg;
  patientData.buttonPressed = buttonState;

  // OLED display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("SMARTCARE PATIENT");

  display.setTextSize(2);
  display.print("BPM: ");
  display.println(beatAvg);

  display.setTextSize(1);
  display.print("Button: ");
  display.println(buttonState ? "PRESSED" : "NORMAL");

  display.display();

  // Send data every second
  if (millis() - lastSendTime >= 1000) {
    lastSendTime = millis();

    esp_err_t result = esp_now_send(
      nurseAddress,
      (uint8_t *)&patientData,
      sizeof(patientData)
    );

    if (result == ESP_OK) {
      Serial.println("Data sent");
    } else {
      Serial.println("Data sending failed");
    }
  }

  delay(50);
}
