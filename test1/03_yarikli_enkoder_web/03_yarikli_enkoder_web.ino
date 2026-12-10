/*
  TEST 1.3 - LM393 Yarikli (Optik) Enkoder + Web Sayfasi
  Kart: Boardoza PULSE S32-S3 (ESP32-S3-WROOM-1)

  Diski sensorun yarigindan gecirerek elle cevirin; her yarik 1 darbe sayilir.
  Sonuc hem seri monitorde hem telefondaki web sayfasinda canli gorunur.

  BAGLANTI (LM393 modul -> ESP32-S3)
    VCC -> +3V3
    DO  -> IO42
    GND -> GND
  Not: Bu sensor tek kanallidir; yonu algilayamaz, yalnizca darbe sayar.

  KULLANIM
    1) Telefondan Wi-Fi'ye baglanin: ESP32_Enkoder  (sifre: 12345678)
    2) Tarayicida http://192.168.4.1 acin
    Dahili RGB LED (IO3): yarik ACIK = yesil, KAPALI = kirmizi

  Arduino-ESP32 core 3.x ve 2.x ile uyumludur.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// ---------- Pinler ----------
const int ENC_PIN = 42;   // LM393 DO
const int RGB_PIN = 3;    // Boardoza dahili RGB LED

// ---------- Enkoder ayarlari ----------
const int YARIK_SAYISI = 20;               // diskteki yarik sayisi = darbe/tur
const unsigned long DEBOUNCE_US = 500;     // LM393 kenar titresimini yok say

// ---------- Wi-Fi ----------
const char* AP_SSID = "ESP32_Enkoder";
const char* AP_PASS = "12345678";
IPAddress apIP(192, 168, 4, 1);
WebServer server(80);
DNSServer dnsServer;

// ---------- Enkoder (kesme) ----------
volatile unsigned long darbe = 0;
volatile unsigned long sonKenarUs = 0;

void IRAM_ATTR enkoderISR() {
  unsigned long simdi = micros();
  if (simdi - sonKenarUs >= DEBOUNCE_US) {
    darbe++;
    sonKenarUs = simdi;
  }
}

unsigned long darbeOku() {
  noInterrupts();
  unsigned long d = darbe;
  interrupts();
  return d;
}

// ---------- RGB LED ----------
void ledYaz(uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(RGB_PIN, r, g, b);
#else
  neopixelWrite(RGB_PIN, r, g, b);
#endif
}

// ---------- Olcum ----------
float rpm = 0;

// ---------- Web sayfasi ----------
const char SAYFA[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Enkoder Testi</title>
<style>
  body{font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif;background:#111;color:#eee;text-align:center;margin:0;padding:24px 16px}
  h2{margin-top:0;font-weight:600}
  .kart{background:#1c1c1e;border-radius:14px;padding:16px;margin:12px auto;max-width:340px}
  .etiket{color:#999;font-size:14px}
  .deger{font-size:44px;font-weight:700;font-variant-numeric:tabular-nums}
  #durum{display:inline-block;width:22px;height:22px;border-radius:50%;vertical-align:middle;background:#555}
  button{margin-top:16px;width:160px;height:56px;font-size:18px;font-weight:600;border:none;border-radius:12px;background:#d33;color:#fff}
  #baglanti{color:#8f8;font-size:13px;margin-top:14px}
</style>
</head>
<body>
  <h2>Yarikli Enkoder Testi</h2>
  <div class="kart"><div class="etiket">Darbe sayisi</div><div class="deger" id="darbe">0</div></div>
  <div class="kart"><div class="etiket">Tur</div><div class="deger" id="tur">0.00</div></div>
  <div class="kart"><div class="etiket">Devir (rpm)</div><div class="deger" id="rpm">0</div></div>
  <div class="kart"><span class="etiket">Sensor: </span><span id="durum"></span> <span id="durumYazi" class="etiket"></span></div>
  <button id="sifirla">SIFIRLA</button>
  <div id="baglanti">Baglaniyor...</div>
<script>
  const $ = id => document.getElementById(id);
  async function guncelle(){
    try{
      const r = await fetch('/veri',{cache:'no-store'});
      const v = await r.json();
      $('darbe').textContent = v.darbe;
      $('tur').textContent = v.tur.toFixed(2);
      $('rpm').textContent = v.rpm.toFixed(0);
      $('durum').style.background = v.acik ? '#30c048' : '#d33';
      $('durumYazi').textContent = v.acik ? 'yarik ACIK' : 'yarik KAPALI';
      $('baglanti').textContent = 'Canli';
    }catch(e){ $('baglanti').textContent = 'Baglanti koptu!'; }
    setTimeout(guncelle, 150);
  }
  $('sifirla').onclick = () => fetch('/sifirla',{cache:'no-store'});
  guncelle();
</script>
</body>
</html>
)HTML";

void handleRoot() { server.send_P(200, "text/html", SAYFA); }

void handleVeri() {
  unsigned long d = darbeOku();
  int acik = digitalRead(ENC_PIN);
  char json[128];
  snprintf(json, sizeof(json), "{\"darbe\":%lu,\"tur\":%.3f,\"rpm\":%.1f,\"acik\":%d}",
           d, (float)d / YARIK_SAYISI, rpm, acik);
  server.send(200, "application/json", json);
}

void handleSifirla() {
  noInterrupts();
  darbe = 0;
  interrupts();
  Serial.println(">> Sayac sifirlandi");
  server.send(204);
}

void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

// ---------- Kurulum ----------
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(ENC_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN), enkoderISR, RISING);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  if (!WiFi.softAP(AP_SSID, AP_PASS)) {
    Serial.println("HATA: Wi-Fi AP baslatilamadi!");
  }
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  dnsServer.start(53, "*", apIP);
  server.on("/", handleRoot);
  server.on("/veri", handleVeri);
  server.on("/sifirla", handleSifirla);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.println("\n===== YARIKLI ENKODER TESTI =====");
  Serial.printf("Wi-Fi: %s / %s  ->  http://192.168.4.1\n", AP_SSID, AP_PASS);
  Serial.println("Diski cevirin; darbe sayisi artmali.");
}

// ---------- Ana dongu ----------
unsigned long sonOlcum = 0, sonDarbe = 0, sonYazilan = 0xFFFFFFFF;
int sonDurum = -1;

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();

  // Sensor durumunu RGB LED'de goster
  int durum = digitalRead(ENC_PIN);
  if (durum != sonDurum) {
    if (durum) ledYaz(0, 40, 0); else ledYaz(40, 0, 0);
    sonDurum = durum;
  }

  // Her 500 ms'de rpm hesapla
  unsigned long simdi = millis();
  if (simdi - sonOlcum >= 500) {
    unsigned long d = darbeOku();
    float dt = (simdi - sonOlcum) / 1000.0;
    rpm = ((float)(d - sonDarbe) / YARIK_SAYISI) / dt * 60.0;
    sonDarbe = d;
    sonOlcum = simdi;

    // Seri monitore yalnizca deger degisince yaz
    if (d != sonYazilan) {
      Serial.printf("darbe=%lu  tur=%.2f  rpm=%.0f\n", d, (float)d / YARIK_SAYISI, rpm);
      sonYazilan = d;
    }
  }
}
