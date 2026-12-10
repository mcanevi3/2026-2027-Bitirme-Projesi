/*
  TEST 1.1 - ESP32-S3-WROOM-1 Kart Testi
  Amac: Kartin saglam oldugunu, dogru ayarlarla yuklendigini gormek.
    - Seri monitore cip bilgisi, flash ve PSRAM boyutu, MAC adresi yazar
    - Dahili RGB LED'i kirmizi -> yesil -> mavi yakar
    - Etraftaki Wi-Fi aglarini tarar (anten / RF testi)

  Seri monitor: 115200 baud
  Arduino-ESP32 core 3.x ve 2.x ile uyumludur.
*/

#include <WiFi.h>

// ESP32-S3-DevKitC-1 v1.0 -> GPIO 48, v1.1 -> GPIO 38, Boardoza PULSE -> GPIO 3
// LED yanmazsa bu degeri degistirin.
const int RGB_LED_PIN = 48;

void ledYaz(uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(RGB_LED_PIN, r, g, b);
#else
  neopixelWrite(RGB_LED_PIN, r, g, b);
#endif
}

void setup() {
  Serial.begin(115200);
  delay(2000); // USB CDC'nin baglanmasi icin bekle

  Serial.println();
  Serial.println("===== ESP32-S3 KART TESTI =====");
  Serial.printf("Cip modeli     : %s (rev %d)\n", ESP.getChipModel(), ESP.getChipRevision());
  Serial.printf("Cekirdek sayisi: %d\n", ESP.getChipCores());
  Serial.printf("CPU frekansi   : %lu MHz\n", (unsigned long)ESP.getCpuFreqMHz());
  Serial.printf("Flash boyutu   : %lu MB\n", (unsigned long)(ESP.getFlashChipSize() / (1024 * 1024)));
  Serial.printf("Bos heap       : %lu KB\n", (unsigned long)(ESP.getFreeHeap() / 1024));

  if (psramFound()) {
    Serial.printf("PSRAM          : VAR, %lu MB\n", (unsigned long)(ESP.getPsramSize() / (1024 * 1024)));
  } else {
    Serial.println("PSRAM          : YOK (ya da Tools > PSRAM ayari yanlis)");
  }

  WiFi.mode(WIFI_STA);
  Serial.print("MAC adresi     : ");
  Serial.println(WiFi.macAddress());

  Serial.println("\nWi-Fi taraniyor...");
  int n = WiFi.scanNetworks();
  if (n <= 0) {
    Serial.println("Ag bulunamadi (anten/RF sorunu olabilir)");
  } else {
    for (int i = 0; i < n && i < 10; i++) {
      Serial.printf("  %2d) %-28s %4d dBm\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
    }
  }
  WiFi.scanDelete();

  Serial.println("\nTest bitti. LED renk dongusu basliyor.");
}

void loop() {
  ledYaz(40, 0, 0); Serial.println("LED: kirmizi"); delay(700);
  ledYaz(0, 40, 0); Serial.println("LED: yesil");   delay(700);
  ledYaz(0, 0, 40); Serial.println("LED: mavi");    delay(700);
  ledYaz(0, 0, 0);  delay(400);
}
