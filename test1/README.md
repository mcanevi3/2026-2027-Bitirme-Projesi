# Test 1: ESP32-S3-WROOM-1 ve enkoderli motor

Sırayla yapın. Bir adım geçmeden sonrakine geçmeyin.

## 0. Arduino IDE ayarları
- Boards Manager: **esp32 by Espressif** (3.x önerilir)
- Tools > Board: **ESP32S3 Dev Module**
- Kartın **USB** yazan portunu kullanıyorsanız: Tools > USB CDC On Boot: **Enabled** (yoksa seri monitör boş kalır). **COM/UART** yazan port için Disabled kalabilir.
- Tools > Flash Size: modüldeki yazıya göre (N8 = 8MB, N16 = 16MB)
- Tools > PSRAM: R8 yazıyorsa **OPI PSRAM**, R2 yazıyorsa **QSPI PSRAM**, yoksa Disabled
- Yükleme başlamazsa: **BOOT** tuşunu basılı tutun, **RST**'ye basıp bırakın, BOOT'u bırakın, sonra tekrar yükleyin.

## 1. `01_kart_testi`: kart sağlam mı?
Yalnızca USB kablosu takılı olsun. Seri monitörü 115200 baud'da açın.
Beklenen çıktı: `ESP32-S3`, 2 çekirdek, doğru flash/PSRAM boyutu ve Wi-Fi ağ listesi. RGB LED renk değiştirmeli; değiştirmiyorsa koddaki `RGB_LED_PIN` değerini 38 yapıp tekrar deneyin.

## 1b. `03_yarikli_enkoder_web`: LM393 yarıklı enkoder (motorsuz)
Amazon'dan alınan sensör, 20 yarıklı diskle çalışan LM393 optik sensördür. Tek kanallıdır: darbe sayar ama dönüş yönünü algılamaz.

| LM393 | ESP32-S3 (Boardoza PULSE) |
|---|---|
| VCC | +3V3 |
| DO | IO42 |
| GND | GND |

1. Kodu yükleyin. Telefonu **ESP32_Enkoder** ağına bağlayın (şifre: 12345678) ve tarayıcıda **http://192.168.4.1** adresini açın.
2. Diski sensörün yarığından geçirip elle çevirin. Darbe sayısı artmalı; 20 darbe 1 tur eder.
3. Sensör ışığı geçirirken kartın RGB LED'i yeşil, geçirmezken kırmızı yanar. LED rengi değişiyor ama sayı artmıyorsa `DEBOUNCE_US` değerini düşürün.

## 2. `02_enkoder_motor_testi`: Hall enkoderli motor (Senaryo B, iki kanallı)

| ESP32-S3 | Bağlantı |
|---|---|
| IO10 | L298N IN1 |
| IO11 | L298N IN2 |
| GND | L298N GND **ve** enkoder GND (ortak toprak) |
| 3V3 | Enkoder VCC (**5V değil**) |
| IO4 | Enkoder A |
| IO5 | Enkoder B |
| - | L298N OUT1/OUT2: motorun iki güç kablosu; L298N 12V: pil (+) |

Kablo renkleri satıcıya göre değişir. Enkoder kartındaki yazılara (M1, M2, GND, VCC, A/C1, B/C2) bakın.

**Test sırası:**
1. **Pil bağlamadan** yükleyin ve tekerleği elle çevirin. `sayac` bir yönde artmalı, ters yönde azalmalı. A ve B değerleri 0 ile 1 arasında değişmeli.
   - Sayaç hiç değişmiyorsa VCC, GND ve A/B kablolarını kontrol edin.
   - Sayaç yalnızca ±1 arasında gidip geliyorsa A ve B'den biri bağlı değildir.
2. `c` gönderin, tekerleği elle **tam 1 tur** çevirin ve tekrar `c` gönderin. Ölçülen darbe sayısını koddaki `CPR` değerine yazın.
3. Pili bağlayın. `f`, `b`, `s`, `+` ve `-` komutlarıyla motoru sürün; rpm değerini satıcının verdiği değerle karşılaştırın.
   - `f` ile sayaç azalıyorsa motorun iki güç kablosunu ya da A ile B'yi yer değiştirin.
4. Sonuçları (CPR, en yüksek rpm, motorun kalktığı en düşük PWM) haftalık nota yazın.
