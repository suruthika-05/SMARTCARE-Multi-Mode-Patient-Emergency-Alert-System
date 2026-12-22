
#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define LED_PIN 2
#define BUZZER_PIN 5

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

typedef struct {
  int heartRate;
  bool buttonPressed;
} PatientData;

PatientData receivedData;

void onDataReceive(const esp_now_recv_info_t *info,
                   const uint8_t *incomingData,
                   int len) {

  if (len != sizeof(receivedData)) return;

  memcpy(&receivedData, incomingData, sizeof(receivedData));

  Serial.println("Patient Data Received");

  Serial.print("Heart Rate: ");
  Serial.println(receivedData.heartRate);

  Serial.print("Button: ");
  Serial.println(receivedData.buttonPressed);

  digitalWrite(LED_PIN, receivedData.buttonPressed);
  digitalWrite(BUZZER_PIN, receivedData.buttonPressed);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("SMARTCARE");
  display.println("NURSE STATION");

  display.setTextSize(2);
  display.print("BPM: ");
  display.println(receivedData.heartRate);

  display.setTextSize(1);
  display.print("Alert: ");
  display.println(receivedData.buttonPressed ? "PRESSED" : "NORMAL");

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("SMARTCARE");
  display.println("Nurse Station");
  display.display();

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  esp_now_register_recv_cb(onDataReceive);

  Serial.println("Nurse Station Ready");
}

void loop() {
  delay(100);
}
