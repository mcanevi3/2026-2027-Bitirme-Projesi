/*
  TEST 1.2 - Enkoderli DC Motor Testi (ESP32-S3 + L298N)
  Amac:
    1) Enkoderin A/B kanallarinin calistigini ve yonunun dogru oldugunu gormek
    2) Cikis milinin bir turundaki darbe sayisini (CPR) OLCMEK
    3) Motoru surup cikis mili devrini (rpm) okumak

  BAGLANTI
    Motor surucu (L298N), mevcut tekerlek koduyla ayni:
      IO10 -> IN1      IO11 -> IN2      GND -> L298N GND (ORTAK TOPRAK)
      L298N OUT1/OUT2 -> motorun iki guc kablosu (M+ / M-)
    Enkoder (motor uzerindeki kucuk kart):
      Enkoder VCC -> ESP32 3V3   (5V'a BAGLAMAYIN: cikislar ESP32'ye 3.3V gelmeli)
      Enkoder GND -> ESP32 GND
      Enkoder A   -> IO4
      Enkoder B   -> IO5
    Kablo renkleri saticiya gore degisir; enkoder kartindaki yazilara bakin.

  SERI KOMUTLAR (115200 baud, "No line ending" ya da "Newline" olabilir)
    f = ileri      b = geri      s = dur
    + = hiz +25    - = hiz -25
    r = sayaci sifirla
    c = kalibrasyon: sayaci sifirlar; tekerlegi ELLE tam 1 tur cevirip
        tekrar 'c' basinca olculen darbe/tur degerini yazar

  Arduino-ESP32 core 3.x ve 2.x ile uyumludur.
*/

// ---------- Pinler ----------
const int IN1_PIN = 10;
const int IN2_PIN = 11;
const int ENC_A   = 4;
const int ENC_B   = 5;

// ---------- Enkoder parametresi ----------
// Cikis milinin bir turundaki darbe sayisi (4x sayim).
// Bilinmiyorsa 'c' kalibrasyonu ile olcun ve buraya yazin.
// Tahmin: motor PPR x disli orani x 4  (or. JGB37-520 110rpm: 11 x 56 x 4 ~ 2464)
float CPR = 2464.0;

// ---------- PWM ----------
const int PWM_FREQ = 1000;
const int PWM_RES  = 8;
const int CH_IN1   = 0; // sadece core 2.x
const int CH_IN2   = 1; // sadece core 2.x

int hiz = 150;
char yon = 'S';

// ---------- Enkoder (4x kuadratur, kesme ile) ----------
volatile long sayac = 0;
volatile uint8_t oncekiDurum = 0;

// Gecis tablosu: [onceki<<2 | simdiki] -> -1, 0, +1
const int8_t QEM[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

void IRAM_ATTR enkoderISR() {
  uint8_t simdiki = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  sayac += QEM[(oncekiDurum << 2) | simdiki];
  oncekiDurum = simdiki;
}

long sayacOku() {
  noInterrupts();
  long s = sayac;
  interrupts();
  return s;
}

void sayacSifirla() {
  noInterrupts();
  sayac = 0;
  interrupts();
}

// ---------- Motor ----------
void pwmKur() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(IN1_PIN, PWM_FREQ, PWM_RES);
  ledcAttach(IN2_PIN, PWM_FREQ, PWM_RES);
#else
  ledcSetup(CH_IN1, PWM_FREQ, PWM_RES); ledcAttachPin(IN1_PIN, CH_IN1);
  ledcSetup(CH_IN2, PWM_FREQ, PWM_RES); ledcAttachPin(IN2_PIN, CH_IN2);
#endif
}

void pwmYaz(int pin, int deger) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(pin, deger);
#else
  ledcWrite(pin == IN1_PIN ? CH_IN1 : CH_IN2, deger);
#endif
}

void motorUygula() {
  if (yon == 'F')      { pwmYaz(IN1_PIN, hiz); pwmYaz(IN2_PIN, 0); }
  else if (yon == 'B') { pwmYaz(IN1_PIN, 0);   pwmYaz(IN2_PIN, hiz); }
  else                 { pwmYaz(IN1_PIN, 0);   pwmYaz(IN2_PIN, 0); }
}

// ---------- Kurulum ----------
bool kalibrasyonda = false;

void setup() {
  Serial.begin(115200);
  delay(2000);

  pwmKur();
  motorUygula(); // acilista motor kapali

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  oncekiDurum = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  attachInterrupt(digitalPinToInterrupt(ENC_A), enkoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), enkoderISR, CHANGE);

  Serial.println("\n===== ENKODER MOTOR TESTI =====");
  Serial.println("Komutlar: f=ileri b=geri s=dur +/-=hiz r=sifirla c=kalibrasyon");
  Serial.println("Once motoru calistirmadan tekerlegi elle cevirin; sayac degismeli.");
}

// ---------- Ana dongu ----------
unsigned long sonYazdirma = 0;
long sonSayac = 0;

void komutIsle(char k) {
  switch (k) {
    case 'f': yon = 'F'; break;
    case 'b': yon = 'B'; break;
    case 's': yon = 'S'; break;
    case '+': hiz = min(255, hiz + 25); break;
    case '-': hiz = max(0, hiz - 25); break;
    case 'r': sayacSifirla(); sonSayac = 0; Serial.println(">> Sayac sifirlandi"); break;
    case 'c':
      if (!kalibrasyonda) {
        yon = 'S'; motorUygula();
        sayacSifirla(); sonSayac = 0;
        kalibrasyonda = true;
        Serial.println(">> KALIBRASYON: tekerlegi elle tam 1 tur cevirin, sonra tekrar 'c'");
      } else {
        long s = sayacOku();
        kalibrasyonda = false;
        Serial.printf(">> Olculen: %ld darbe/tur. Koddaki CPR degerini %ld yapin.\n", labs(s), labs(s));
      }
      return;
    default: return; // \r, \n vb. yoksay
  }
  motorUygula();
  Serial.printf(">> Yon: %c  Hiz(PWM): %d\n", yon, hiz);
}

void loop() {
  while (Serial.available()) komutIsle((char)Serial.read());

  unsigned long simdi = millis();
  if (simdi - sonYazdirma >= 250) {
    long s = sayacOku();
    float dt = (simdi - sonYazdirma) / 1000.0;
    float rpm = ((s - sonSayac) / CPR) / dt * 60.0;
    sonSayac = s;
    sonYazdirma = simdi;

    if (!kalibrasyonda) {
      Serial.printf("sayac=%8ld  tur=%7.2f  rpm=%7.1f  A=%d B=%d  yon=%c pwm=%d\n",
                    s, s / CPR, rpm, digitalRead(ENC_A), digitalRead(ENC_B), yon, hiz);
    } else {
      Serial.printf("[kalibrasyon] sayac=%ld\n", s);
    }
  }
}
