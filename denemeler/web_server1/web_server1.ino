/*
  ESP32-S3 + L298N : Telefondan tekerlek kontrolu
  - ESP32 kendi Wi-Fi agini acar: ESP32_S3_Telefon (sifre 12345678)
  - Telefonda http://192.168.4.1 -> ileri/geri/sol/sag butonlari + hiz ayari
  - Yon butonuna TEK TIKLA motor doner, DUR (kirmizi) butonuna basinca durur
  - Guvenlik: sayfa 300 ms'de bir kalp atisi yollar; 1 sn gelmezse
    (baglanti koparsa / sayfa kapanirsa) motorlar otomatik durur
  - Tek motor bagliysa sadece A kanali (ENA/IN1/IN2) yeterli; B bos kalabilir

  BAGLANTI (ESP32-S3 -> L298N)
    GPIO 4  -> ENA   (ENA ustundeki jumper'i CIKAR)
    GPIO 5  -> IN1
    GPIO 6  -> IN2
    GPIO 7  -> ENB   (ENB ustundeki jumper'i CIKAR)
    GPIO 15 -> IN3
    GPIO 16 -> IN4
    GND     -> L298N GND   (ORTAK TOPRAK SART!)
  L298N 12V girisi -> motor bataryasi (+), GND -> batarya (-)
  Motor A -> OUT1/OUT2, Motor B -> OUT3/OUT4

  Arduino-ESP32 core 3.x ve 2.x ile derlenir.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// ---------- Pinler ----------
const int ENA = 4;
const int IN1 = 5;
const int IN2 = 6;
const int ENB = 7;
const int IN3 = 15;
const int IN4 = 16;

// ---------- PWM ----------
const int PWM_FREQ = 1000;   // 1 kHz: L298N icin uygun
const int PWM_RES  = 8;      // 0-255
const int CH_A = 0;          // sadece core 2.x icin
const int CH_B = 1;

// ---------- Wi-Fi ----------
const char* AP_SSID = "ESP32_S3_Telefon";
const char* AP_PASS = "12345678";
IPAddress apIP(192, 168, 4, 1);

WebServer server(80);
DNSServer dnsServer;

// ---------- Durum ----------
int hiz = 200;                       // 0-255
unsigned long sonKomutZamani = 0;
const unsigned long FAILSAFE_MS = 1000;   // 1 sn kalp atisi gelmezse dur
char aktifYon = 'S';

// ---------- PWM yardimcilari (core 2.x / 3.x uyumlu) ----------
void pwmKur() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);
#else
  ledcSetup(CH_A, PWM_FREQ, PWM_RES); ledcAttachPin(ENA, CH_A);
  ledcSetup(CH_B, PWM_FREQ, PWM_RES); ledcAttachPin(ENB, CH_B);
#endif
}

void pwmYaz(int pin, int deger) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(pin, deger);
#else
  ledcWrite(pin == ENA ? CH_A : CH_B, deger);
#endif
}

// ---------- Motor fonksiyonlari ----------
// yon: +1 ileri, -1 geri, 0 dur
void motorA(int yon, int pwm) {
  digitalWrite(IN1, yon > 0);
  digitalWrite(IN2, yon < 0);
  pwmYaz(ENA, yon == 0 ? 0 : pwm);
}

void motorB(int yon, int pwm) {
  digitalWrite(IN3, yon > 0);
  digitalWrite(IN4, yon < 0);
  pwmYaz(ENB, yon == 0 ? 0 : pwm);
}

void hareket(char y) {
  aktifYon = y;
  switch (y) {
    case 'F': motorA( 1, hiz); motorB( 1, hiz); break;  // ileri
    case 'B': motorA(-1, hiz); motorB(-1, hiz); break;  // geri
    case 'L': motorA(-1, hiz); motorB( 1, hiz); break;  // sola don (yerinde)
    case 'R': motorA( 1, hiz); motorB(-1, hiz); break;  // saga don (yerinde)
    default:  motorA( 0, 0);   motorB( 0, 0);   aktifYon = 'S'; break;
  }
}

// ---------- Web sayfasi ----------
const char SAYFA[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>ESP32 Motor</title>
<style>
 body{font-family:-apple-system,sans-serif;text-align:center;margin:0;padding:20px;
      background:#111;color:#eee;-webkit-user-select:none;user-select:none}
 .grid{display:grid;grid-template-columns:repeat(3,90px);gap:12px;justify-content:center;margin:25px 0}
 button{height:90px;font-size:32px;border:none;border-radius:16px;background:#0a84ff;color:#fff;
        touch-action:none;-webkit-touch-callout:none}
 button.aktif{background:#30c048}
 #stop{background:#d33}
 input{width:80%}
 #durum{color:#8f8}
</style></head><body>
<h2>ESP32-S3 Tekerlek Kontrol</h2>
<div class="grid">
 <div></div><button data-d="F">&#9650;</button><div></div>
 <button data-d="L">&#9664;</button><button id="stop" data-d="S">&#9632;</button><button data-d="R">&#9654;</button>
 <div></div><button data-d="B">&#9660;</button><div></div>
</div>
<p>Hiz: <span id="hv">200</span></p>
<input type="range" id="hiz" min="0" max="255" value="200">
<p id="durum">Hazir</p>
<script>
let yon='S', zamanlayici=null;
const hizEl=document.getElementById('hiz'), hv=document.getElementById('hv'), durum=document.getElementById('durum');
function gonder(){
  fetch('/cmd?d='+yon+'&s='+hizEl.value).then(()=>{durum.textContent='Yon: '+yon})
    .catch(()=>{durum.textContent='Baglanti yok!'});
}
// Tek tiklama: yon butonuna bas -> DUR'a basana kadar (veya baska yon secene kadar) devam eder
function sec(d){
  yon=d; gonder();
  document.querySelectorAll('button').forEach(x=>x.classList.toggle('aktif',x.dataset.d===d && d!=='S'));
}
// Kalp atisi: hareket varken 300 ms'de bir ayni komutu tekrar gonder (baglanti kontrolu icin)
setInterval(()=>{ if(yon!=='S') gonder(); },300);
document.querySelectorAll('button').forEach(b=>{
  b.addEventListener('click',()=>sec(b.dataset.d));
});
hizEl.oninput=()=>{hv.textContent=hizEl.value; if(yon!=='S') gonder();};  // hiz canli guncellenir
</script></body></html>
)HTML";

void handleRoot() {
  server.send_P(200, "text/html", SAYFA);
}

void handleCmd() {
  if (server.hasArg("s")) {
    hiz = constrain(server.arg("s").toInt(), 0, 255);
  }
  char d = server.hasArg("d") ? server.arg("d")[0] : 'S';
  sonKomutZamani = millis();
  if (d != aktifYon || d != 'S') {
    if (d != aktifYon) { Serial.print("Komut: "); Serial.print(d); Serial.print("  hiz: "); Serial.println(hiz); }
    hareket(d);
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
  delay(1000);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pwmKur();
  hareket('S');                       // acilista motorlar kesin dursun

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  if (!WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 4)) Serial.println("HATA: AP acilamadi!");
  WiFi.setTxPower(WIFI_POWER_8_5dBm); // kararlilik icin; menzil lazimsa silebilirsin

  dnsServer.start(53, "*", apIP);
  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.print("Hazir: http://"); Serial.println(WiFi.softAPIP());
}

// ---------- Ana dongu ----------
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();

  // Failsafe: telefon koparsa / sayfa kapanirsa motor durur
  if (aktifYon != 'S' && millis() - sonKomutZamani > FAILSAFE_MS) {
    Serial.println("Komut gelmedi -> DUR");
    hareket('S');
  }
}