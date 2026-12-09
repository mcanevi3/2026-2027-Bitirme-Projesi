# Senaryo B: JGB37-520 12V Hall enkoderli motor

Başvurudaki asıl tasarım bu senaryo. Fiyat ve stok bilgileri 09.12.2026 tarihinde sitelerden okundu. Fiyatlar TL ve KDV dahildir; sipariş vermeden önce stoğu tekrar kontrol edin.

**Senaryo A da alınacaksa** 1.3'teki ortak kalemleri yalnızca bir kez alın. Ortak sensörler iki platform arasında taşınabilir.

> ⚠️ **Önemli:** 09.12.2026 itibarıyla 110, 333 ve 530 rpm enkoderli JGB37-520'nin hiçbiri hiçbir sitede stokta yok. Stokta yalnızca 1000 ve 1590 rpm var; bu hızlar bir süpürge robotu için fazla. Direnç.net'e stok tarihini sorun. Motorlar gelene kadar Senaryo A ile ilerlenebilir.

---

## 1. Önerilen sepet (3 site)

### 1.1 Direnç.net: motor ve sürücü
Ücretsiz kargo 1500 TL ve üzeri siparişte geçerli.

| Ürün | Adet | Birim | Tutar | Link |
|---|---|---|---|---|
| JGB37-520 12V **110 rpm** enkoderli motor | 2 | 673,20 | 1.346,40 | https://www.direnc.net/jgb37-520-12v-110rpm-enkoderli-motor |
| TB6612FNG çift motor sürücü | 1 | 85,68 | 85,68 | https://www.direnc.net/tb6612fng-dc-ve-step-motor-surucu-modulu |
| **Toplam** | | | **1.432,08** | |

Ücretsiz kargo sınırına 68 TL kalıyor. A ile birlikte alınırsa ikinci bir TB6612 eklenir (toplam 1.517,76 TL) ve sınır aşılır.

### 1.2 Motorobit: mekanik parçalar
Ücretsiz kargo 2500 TL ve üzeri siparişte geçerli.

| Ürün | Adet | Birim | Tutar | Link |
|---|---|---|---|---|
| 37 mm motor tutucu | 2 | 109,20 | 218,40 | https://www.motorobit.com/37-mm-motor-tutucu |
| 6 mm milden altıgen (hex) teker kaplinine | 2 | 124,80 | 249,60 | https://www.motorobit.com/6mm-motor-safti-ile-uyumlu-hex-tekerlek-kaplini |
| 65x27 teker | 2 | 312,00 | 624,00 | https://www.motorobit.com/65x27-tekerlek-kirmizi |
| Metal sarhoş teker (14 mm bilye) | 1 | 37,44 | 37,44 | https://www.motorobit.com/sarhos-tekerlek-metal |
| **Toplam** | | | **1.129,44** | + kargo |

> ⚠️ Teker sayfasında göbek ölçüsü yazmıyor. Sipariş vermeden önce Motorobit'e tekerin 12 mm hex kaplinle uyumlu olup olmadığını sorun. Uyumlu değilse bkz. 2.3 (3D baskı teker).

### 1.3 Robotistan: ortak elektronik (A ile paylaşılır)
Ücretsiz kargo 1500 TL ve üzeri siparişte geçerli.

| Ürün | Adet | Birim | Tutar | Link |
|---|---|---|---|---|
| MPU6050 (GY-521) | 1 | 124,35 | 124,35 | https://www.robotistan.com/mpu6050-6-eksen-ivme-ve-gyro-sensoru-6-dof-3-axis-accelerometer-and-gyros |
| HC-SR04 ultrasonik | 1 | 65,28 | 65,28 | https://www.robotistan.com/hc-sr04-ultrasonik-mesafe-sensoru |
| ACS712 ±5A akım sensörü | 2 | 77,10 | 154,20 | https://www.robotistan.com/acs712-akim-sensoru-current-sensor-carrier-5-to-5a |
| INA219 I2C güç sensörü | 1 | 84,56 | 84,56 | https://www.robotistan.com/ina219-i2c-3-2a-akim-sensoru |
| LM2596 ayarlı voltaj düşürücü | 2 | 70,88 | 141,76 | https://www.robotistan.com/mini-ayarlanabilir-3a-voltaj-regulator-karti-lm2596-adj |
| 3S 40A BMS | 1 | 92,64 | 92,64 | https://www.robotistan.com/40a-pil-koruma-karti |
| 18650 için 3'lü pil yuvası | 1 | 29,22 | 29,22 | https://www.robotistan.com/18650-pil-icin-3lu-pil-yuvasi-pil-yatagi |
| Aktif buzzer modülü | 1 | 26,11 | 26,11 | https://www.robotistan.com/ses-karti-buzzer-karti |
| TCRT5000 KY-033 | 1 | 54,09 | 54,09 | https://www.robotistan.com/ky033-cizgi-takip-modulu |
| ESP32 ESP-32S, 30 pin | 1 | 434,60 | 434,60 | https://www.robotistan.com/esp32-esp-32s-wifi-bluetooth-dual-mode-gelistirme-karti |
| **Toplam** | | | **1.206,81** | A'nın kiti ve diski de eklenirse 1.691,78 TL olur ve ücretsiz kargo sınırı aşılır |

### 1.4 Toplam
| | Tutar |
|---|---|
| Direnç.net | 1.432,08 |
| Motorobit | 1.129,44 + kargo |
| Robotistan (ortak) | 1.206,81 |
| **Senaryo B toplamı** | **≈ 3.768 TL + kargo** |
| Yalnızca tahrik ve mekanik (1.1 ve 1.2) | ≈ 2.562 TL; 3D baskı teker ile ≈ 1.688 TL |

### 1.5 Platform
Robotistan'da 37 mm motora uygun bir şasi bulunamadı; alüminyum 2WD gövde stokta yok. En ucuz ve en basit çözüm **3D baskı taban plakası**:
- PLA, 4–5 mm kalınlık.
- Motor tutucular ve sarhoş teker için M3 delikleri.

Gövde zaten 3D baskı olacağı için ek maliyeti yok denecek kadar az. Alternatif olarak yerel bir atölyeye 3–4 mm pleksi ya da kontrplak kestirilebilir.

---

## 2. Alternatifler (linkli)

### 2.1 Enkoderli 37 mm motor

| Site | Ürün | Fiyat | Stok | Link | Not |
|---|---|---|---|---|---|
| Direnç.net | JGB37-520 60 rpm | 673,20 | **Yok** | https://www.direnc.net/jgb37-520-12v-60rpm-enkoderli-motor | ≈ 0,20 m/s; yavaş ama kullanılabilir |
| Direnç.net | JGB37-520 **110 rpm** | 673,20 | **Yok** | https://www.direnc.net/jgb37-520-12v-110rpm-enkoderli-motor | **Önerilen**, ≈ 0,37 m/s |
| Direnç.net | JGB37-520 333 rpm | 673,20 | **Yok** | https://www.direnc.net/jgb37-520-12v-330rpm-enkoderli-motor | ≈ 1,13 m/s; kabul edilebilir |
| Direnç.net | JGB37-520 530 rpm | 673,20 | **Yok** | https://www.direnc.net/jgb37-520-12v-530rpm-enkoderli-motor | ≈ 1,80 m/s; fazla hızlı |
| Direnç.net | JGB37-520 1000 rpm | 673,20 | Var | https://www.direnc.net/jgb37-520-12v-1000rpm-enkoderli-motor | ≈ 3,4 m/s; önerilmez |
| Robotistan | JGB37-520 1000 rpm | 621,75 | Var | https://www.robotistan.com/jgb37-520-12v-1000rpm-encoderli-dc-motor | Robotistan'daki tek enkoderli 37 mm motor |
| Samm | L tipi enkoderli, 240 rpm, 1:42 | 851,94 | **Yok** | https://market.samm.com/l-tipi-enkoderli-metal-disli-dc-motor | Çıkış milinde 546 PPR, A/B fazlı Hall |
| Samm | 12V enkoderli, 251 rpm, 43,8:1 | 1.131,98 | **Yok** | https://market.samm.com/12v-enkoderli-metal-reduktorlu-dc-motor | Çıkış milinde 700 CPR |
| F1depo | 37 mm, 251 rpm | 1.836,00 | **Yok** | https://www.f1depo.com/urun/12v-37mm-251-rpm-encoderli-reduktorlu-dc-motor | Sıkışma akımı 6,5 A; TB6612 için fazla |
| Robocombo | Pololu 37D 70:1 (~150 rpm) | 4.473,00 | Var | https://robocombo.com/pololu-701-enkoderli-metal-disli-reduktorlu-motor-2609232032 | Stokta olan tek düşük devirli seçenek ama çok pahalı |

> Robotistan'da 107 ve 200 rpm JGB37 de var (419,06 TL), ancak bu sürümlerde **enkoder yok**. Bu yüzden bu senaryoya uygun değil.
> https://www.robotistan.com/12v-37mm-107-rpm-reduktorlu-dc-motor

### 2.2 37 mm motor tutucu

| Site | Fiyat | Stok | Link |
|---|---|---|---|
| Motorobit (tek) | 109,20 | Var | https://www.motorobit.com/37-mm-motor-tutucu |
| F1depo (tek) | 122,40 | **Yok** | https://www.f1depo.com/urun/37mm-metal-motor-tutucu-1-adet-motor-sabitleme-aparati |
| Samm, Pololu (çift) | 766,14 | **Yok** | https://market.samm.com/pololu-37d-metal-reduktorlu-motor-icin-aluminyum-l-braket-cifti |
| Robotistan, Pololu L tipi (çift) | 779,67 | Var | https://www.robotistan.com/aluminyum-l-tipi-37d-motor-tutucu |

Tutucu 3D baskı ile de yapılabilir: 37 mm kelepçe ve motorun ön yüzündeki 6 adet M3 deliği kullanılır.

### 2.3 Teker ve kaplin (6 mm D mil)

| Site | Ürün | Fiyat | Stok | Link |
|---|---|---|---|---|
| Motorobit | 6 mm hex teker kaplini | 124,80 | Var | https://www.motorobit.com/6mm-motor-safti-ile-uyumlu-hex-tekerlek-kaplini |
| Robotistan | Altıgen kaplin, 6 mm, 30 mm | 81,45 | Var | https://www.robotistan.com/robot-araba-tekerlek-altigen-kaplin-6mm-30mm |
| Motorobit | 65x27 teker | 312,00 | Var | https://www.motorobit.com/65x27-tekerlek-kirmizi |
| Robolink | 65x27 mm plastik teker | 372,00 | **Yok** | https://www.robolinkmarket.com/65x27mm-plastik-tekerlek |
| Robotistan | Pololu 6 mm göbek (çift) | 871,69 | Var | https://www.robotistan.com/6mm-motor-baglanti-elemani-cifti-m3-sabitleme-vida-delikli-universal-al |

**3D baskı teker** (önerilen yedek plan):
- PLA jant ve 6 mm D delikli göbek, M3 set vidası ile sabitlenir.
- Lastik TPU'dan basılır ya da jantın üstüne bir O-ring geçirilir.
- Bu yol teker ve kaplin için ödenecek 873,60 TL'yi ortadan kaldırır.
- TPU zaten başvurudaki filament listesinde var.

### 2.4 Sarhoş teker

| Site | Fiyat | Stok | Link | Not |
|---|---|---|---|---|
| Robotistan | 27,98 | Var | https://www.robotistan.com/sarhos-tekerlek-arduino-robot-araba-projeleri | |
| Motorobit | 37,44 | Var | https://www.motorobit.com/sarhos-tekerlek-metal | 14 mm bilye |
| Robotistan | 38,55 | Var | https://www.robotistan.com/delikli-metal-sarhos-teker | 14 mm bilye, 21 mm yükseklik |
| Motorobit W420 | 53,04 | Var | https://www.motorobit.com/w420-celik-bilyali-sarhos-teker | |
| Robotistan | 96,37 | Var | https://www.robotistan.com/metal-bilyeli-sarhos-teker | 20 mm bilye, 1–1,5 kg için en sağlam seçenek |
| Direnç.net, Pololu 3/4" | 275,40 | Var | https://www.direnc.net/sarhos-teker-ball-caster-with-34-metal-ball-pololu | |

### 2.5 TB6612FNG
- Direnç.net, 85,68 TL: https://www.direnc.net/tb6612fng-dc-ve-step-motor-surucu-modulu
- Robocombo, 123,50 TL: https://robocombo.com/tb6612fng-cift-motor-surucu-karti
- Motorobit, 312 TL: https://www.motorobit.com/cift-motor-surucu-karti-tb6612fng

---

## 3. Teknik notlar

### 3.1 Hız seçimi (65 mm teker, çevre 204 mm)
`v = π × 0,065 × rpm / 60`

| rpm | Teker hızı | Dişli oranı (tahmini) | Çözünürlük (11 PPR, 4x) |
|---|---|---|---|
| 110 | 0,37 m/s | ~1:90 | ~4000 sayım/tur (0,05 mm/sayım) |
| 333 | 1,13 m/s | ~1:30 | ~1300 sayım/tur |
| 530 | 1,80 m/s | ~1:19 | ~830 sayım/tur |
| 1000 | 3,40 m/s | ~1:10 | ~440 sayım/tur |

- **110 rpm neden öneriliyor:** Robot süpürgeler genelde 0,25–0,35 m/s'de çalışır. 110 rpm hem en yüksek torku hem en iyi enkoder çözünürlüğünü verir, PWM de geniş bir aralıkta kullanılır.
- **530 rpm neden uygun değil:** Bu hızda motor çoğunlukla %20–30 PWM'de çalışır. Bu bölgede tork düşer, ölü bölge büyür ve PID ayarı zorlaşır.
- **Değerler tahmini:** Dişli oranı ve PPR ürün sayfalarında yazmıyor. İlk testte tekeri elle 10 tur çevirip sayımı ölçün.

### 3.2 Enkoder bağlantısı
- **Kablolar:** Enkoderli JGB37'de 6 kablo bulunur: Motor+, Motor−, VCC, GND, A ve B.
- **Pinler:** A/B fazları başvurudaki PCNT pin tablosuna birebir oturur. Sol motor GPIO 25/26, sağ motor GPIO 27/33. 4x kuadratür sayım ve glitch filtresi kullanın.
- **Besleme:** Enkoderi **3,3 V** ile besleyin; Hall çıkışları o zaman ESP32 için güvenli olur.

### 3.3 Mekanik
- **Taban yüksekliği:** Motor tutucu motoru tabanın altına asar. Teker yarıçapı 32,5 mm, motor ekseni tabanın ~20 mm altında olduğundan taban yerden yaklaşık 50 mm yüksekte olur.
- **Sarhoş teker yüksekliği:** Sarhoş teker yaklaşık 21–22 mm yüksekliğinde. Aradaki ~28 mm farkı M3 aralayıcı veya 3D baskı bir yükseltici ile kapatın; yoksa robot öne eğilir.
- **Boyut:** Enkoderli motor ~75 mm uzunluğunda. İki motor yan yana ve teker kaplinleri ile toplam genişlik ~200 mm'yi bulur; taban plakasını buna göre tasarlayın.

### 3.4 Elektrik
- **TB6612 sınırları:** VM en fazla 15 V olduğu için 3S ile uyumlu. Kanal başına 1,2 A sürekli ve 3,2 A tepe akım verir.
- **Kalkış ve sıkışma akımı:** JGB37'nin bu akımları ürün sayfalarında yazmıyor. ACS712 ile yazılımsal akım sınırı uygulayın ve PWM'e slew-rate koyun (başvurudaki risk tablosunda zaten var). Sıkışma akımı ölçümde TB6612'nin sınırını aşarsa L298N ya da BTS7960 gibi daha güçlü bir sürücü düşünülebilir.
- **ACS712-5A:** Hassasiyeti 185 mV/A, çıkışı 2,5 V merkezlidir. JGB37 akımlarında (yüzlerce mA ile birkaç A arası) anlamlı bir sinyal verir. 5 V ile beslenir, çıkışını ADC1 pinlerine (34 ve 35) bağlayın.
- **HC-SR04:** **ECHO çıkışı 5 V'tur**. ESP32'ye bağlamak için gerilim bölücü kullanın (1 kΩ / 2 kΩ).
- **ESP32:** Başvurudaki pin tablosu 30 pinli DevKit'te birebir var. ESP32-S3 kullanılırsa pin tablosunu değiştirmek gerekir, çünkü S3'te GPIO 22–25 yok.
- **Mevcut kompakt L298N:** Testlerde kullanılan kompakt L298N kartı MX1508 tipindeyse yaklaşık 10 V sınırı vardır. Kartın üzerindeki yongayı kontrol etmeden 3S'e bağlamayın.

### 3.5 Listede olmayanlar
- **18650 hücreler:** fiyatlarına bakılmadı.
- **12,6 V şarj adaptörü:** Robotistan'da bulunamadı. İlk aşamada laboratuvardaki ayarlı DC kaynak kullanılabilir.
- **Süpürme grubu bu listede yok:** blower fan, N20 yan fırça motoru ve VL53L0X; ayrı bir alımda değerlendirilecek.
