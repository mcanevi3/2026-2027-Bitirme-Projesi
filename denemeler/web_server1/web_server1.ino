/*
  ESP32-S3 (Boardoza PULSE S32-S3) : Web'den Dahili RGB LED Kontrolu
  - Wi-Fi AP: ESP32_S3_LED (sifre: 12345678)
  - Adres   : http://192.168.4.1
  - Dahili RGB LED pini: GPIO 3 (RGB • IO3)
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// Boardoza PULSE S32-S3 dahili RGB LED pini
const int LED_PIN = 3;

// ---------- Wi-Fi ----------
const char* AP_SSID = "ESP32_S3_LED";
const char* AP_PASS = "12345678";
IPAddress apIP(192, 168, 4, 1);

WebServer server(80);
DNSServer dnsServer;

// ---------- Durum ----------
char aktifMod = 'O';               // O: Kapali, G: Yesil, R: Kirmizi, B: Mavi, P: Polis, W: Renk Dongusu
unsigned long blinkAralik = 300;   // ms
unsigned long sonZaman = 0;
bool ledAcik = false;
int adim = 0;

// ---------- RGB LED yardimcisi (core 2.x / 3.x uyumlu) ----------
void ledYaz(uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(LED_PIN, r, g, b);
#else
  neopixelWrite(LED_PIN, r, g, b);
#endif
}

void ledGuncelle() {
  unsigned long simdi = millis();

  if (aktifMod == 'O') {
    ledYaz(0, 0, 0);               // Kapali
    return;
  }
  if (aktifMod == 'G') {
    ledYaz(0, 60, 0);              // Sabit Yesil
    return;
  }

  if (simdi - sonZaman < blinkAralik) return;
  sonZaman = simdi;
  ledAcik = !ledAcik;

  switch (aktifMod) {
    case 'R':                      // Kirmizi Yanip Sonme
      ledYaz(ledAcik ? 60 : 0, 0, 0);
      break;
    case 'B':                      // Mavi Yanip Sonme
      ledYaz(0, 0, ledAcik ? 60 : 0);
      break;
    case 'P':                      // Polis (Kirmizi / Mavi)
      if (ledAcik) ledYaz(60, 0, 0);
      else         ledYaz(0, 0, 60);
      break;
    case 'W': {                    // Renk Dongusu
      const uint8_t renkler[6][3] = {
        {60, 0, 0}, {60, 40, 0}, {0, 60, 0},
        {0, 60, 60}, {0, 0, 60}, {60, 0, 60}
      };
      adim = (adim + 1) % 6;
      ledYaz(renkler[adim][0], renkler[adim][1], renkler[adim][2]);
      break;
    }
  }
}

// ---------- Web sayfasi ----------
const char SAYFA[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>ESP32-S3 LED</title>
<style>
 body{font-family:-apple-system,sans-serif;text-align:center;margin:0;padding:24px;
      background:#111;color:#eee;-webkit-user-select:none;user-select:none}
 .grid{display:grid;grid-template-columns:repeat(2,140px);gap:14px;justify-content:center;margin:24px 0}
 button{height:70px;font-size:17px;font-weight:600;border:none;border-radius:14px;color:#fff;cursor:pointer}
 button.aktif{outline:3px solid #fff}
 .g{background:#28a745} .r{background:#dc3545} .b{background:#0a84ff}
 .p{background:#6f42c1} .w{background:#e67e22} .o{background:#444}
 input{width:280px}
 #durum{color:#8f8;margin-top:16px}
</style></head><body>
<h2>ESP32-S3 LED Kontrol</h2>
<div class="grid">
 <button class="g" data-m="G">Sabit Yesil</button>
 <button class="r" data-m="R">Kirmizi Blink</button>
 <button class="b" data-m="B">Mavi Blink</button>
 <button class="p" data-m="P">Polis (K/M)</button>
 <button class="w" data-m="W">Renk Dongusu</button>
 <button class="o" data-m="O">Kapat</button>
</div>
<p>Blink Hizi: <span id="hv">300</span> ms</p>
<input type="range" id="hiz" min="50" max="1000" step="50" value="300">
<p id="durum">Hazir</p>
<script>
let mod='O';
const hizEl=document.getElementById('hiz'), hv=document.getElementById('hv'), durum=document.getElementById('durum');
function gonder(){
  fetch('/led?m='+mod+'&t='+hizEl.value)
    .then(()=>{durum.textContent='Aktif Mod: '+mod;})
    .catch(()=>{durum.textContent='Baglanti yok!';});
}
document.querySelectorAll('button').forEach(b=>{
  b.addEventListener('click',()=>{
    mod=b.dataset.m;
    document.querySelectorAll('button').forEach(x=>x.classList.toggle('aktif',x.dataset.m===mod));
    gonder();
  });
});
hizEl.oninput=()=>{ hv.textContent=hizEl.value; gonder(); };
</script></body></html>
)HTML";

void handleRoot() {
  server.send_P(200, "text/html", SAYFA);
}

void handleLed() {
  if (server.hasArg("t")) {
    blinkAralik = constrain(server.arg("t").toInt(), 50, 1000);
  }
  if (server.hasArg("m")) {
    aktifMod = server.arg("m")[0];
    sonZaman = 0; // Yeni moda aninda gec
    Serial.print("Mod: "); Serial.print(aktifMod);
    Serial.print("  Hiz: "); Serial.println(blinkAralik);
  }
  server.send(204);
}

void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

// ---------- Kurulum ----------
void setup() {
  Serial.begin(115200);
  delay(500);
  ledYaz(0, 0, 0);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 4);

  dnsServer.start(53, "*", apIP);
  server.on("/", handleRoot);
  server.on("/led", handleLed);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.print("Hazir: http://"); Serial.println(WiFi.softAPIP());
}

// ---------- Ana dongu ----------
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  ledGuncelle();
}