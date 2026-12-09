# Senaryo A: Sarı TT motor, yarıklı disk ve LM393 hız sensörü

Bu, en ucuz prototip seçeneği. Fiyat ve stok bilgileri 09.12.2026 tarihinde sitelerden okundu. Fiyatlar TL ve KDV dahildir; sipariş vermeden önce stoğu tekrar kontrol edin.

**Senaryo B de alınacaksa** 1.3'teki ortak kalemleri yalnızca bir kez alın. Ortak sensörler iki platform arasında taşınabilir.

---

## 1. Önerilen sepet (2 site)

### 1.1 Robotistan: gövde ve tahrik
Ücretsiz kargo 1500 TL ve üzeri siparişte geçerli.

| Ürün | Adet | Birim | Tutar | Link |
|---|---|---|---|---|
| REX Chassis 2WD Platform (kırmızı) | 1 | 422,79 | 422,79 | https://www.robotistan.com/platforma-cok-amacli-mobil-robot-platformu-turuncu |
| Disk Enkoder, 20 yarık, 2'li paket | 1 | 62,18 | 62,18 | https://www.robotistan.com/disk-enkoder-robot-platformalariyla-uyumludur |

- **Kitin içeriği:** 2 adet 6V 250 rpm TT motor (çift milli), 2 adet 65 mm teker, metal bilyeli sarhoş teker, 2 katlı pleksi gövde, motor tutucular ve aralayıcılar.
- **Kitte olmayanlar:** enkoder diski ve pil yuvası. Disk ayrıca alınıyor.
- **Montaj kılavuzu:** https://robotistan.tsoftcdn.com/Data/EditorFiles/Emirhan%20Yeti%C5%9Fkin/REX_Chassis.pdf

**Kitin vida seti** (ürün sayfası ve montaj kılavuzuna göre). Kitte **hiç yedek parça yok**; her vida ve somun montajda kullanılıyor.

| Parça | Adet | Kullanıldığı yer |
|---|---|---|
| M3×30 mm vida | 4 | Motorlar: her motor 2 vidayla, T tutucuların ve motor gövdesinin içinden geçiyor |
| M3×6 mm vida | 6 | 2'si sarhoş tekerde, 4'ü üst katı aralayıcılara bağlarken |
| M3 somun | 10 | 4'ü motorlarda, 2'si sarhoş tekerde, 4'ü 30 mm aralayıcılarda |
| M3×25 mm aralayıcı, pirinç, dişi-erkek | 2 | Sarhoş teker |
| M3×30 mm aralayıcı, pirinç, dişi-erkek | 4 | Alt ve üst kat arası (~30 mm boşluk) |
| Motor sabitleme parçası (pleksi T) | 4 | Her motor için 2 adet |

> **Yerleşim:** Kılavuza göre motorlar alt plakanın **üstüne** oturuyor, sarhoş teker ise plakanın altına asılıyor. Mil merkezi plakanın ~11 mm üstünde, disk yarıçapı ise 12 mm. Bu yüzden diskin alt kenarı plakaya çok yakın kalıyor ve hız sensörü **diskin arkasına (yatay) veya üstüne (dikey)** konmalı.

### 1.1b Robotistan: ek vida, somun ve aralayıcı
Kitte yedek parça olmadığı için sensörler, kartlar ve sensör tutucu için gerekenler. Sayfadaki fiyatlar **adet başına**. Ürün linklerinde "10-adet" geçtiği için satış biriminin 1 adet mi 10 adet mi olduğunu sepette kontrol edin.

| Ürün | Adet | Birim | Tutar | Kullanım | Link |
|---|---|---|---|---|---|
| M3×10 mm YSB yıldız başlı vida | 20 | 2,23 | 44,60 | LM393 sensörleri, pil yuvası ve BMS montajı | https://www.robotistan.com/m3-10mm-ysb-yildiz-silindirik-bas-metrik-vida-10-adet |
| M3×6 mm YSB yıldız başlı vida | 20 | 1,20 | 24,00 | Kartları aralayıcıların üstüne bağlamak için | https://www.robotistan.com/m3-6mm-ysb-yildiz-silindirik-bas-metrik-vida-10-adet |
| M3×40 mm YSB yıldız başlı vida | 4 | 3,43 | 13,72 | 3D baskı sensör tutucu motor vidalarına sıkıştırılırsa, 30 mm vidaların yerine | https://www.robotistan.com/m3-40mm-ysb-yildiz-silindirik-bas-metrik-vida-10-adet |
| M3 somun | 40 | 1,30 | 52,00 | Genel kullanım ve yedek | https://www.robotistan.com/m3-somun-50-adet |
| 10 mm M3 metal dişi-erkek aralayıcı | 16 | 4,97 | 79,52 | ESP32, TB6612, INA219, 2×LM2596 kartlarını plakadan yükseltmek için | https://www.robotistan.com/10mm-m3-metal-disi-erkek-aralayici-standoff-paketi-4-adet |
| **Toplam** | | | **213,84** | | |

- **Aralayıcı montajı:** Aralayıcının erkek ucu pleksi deliğinden geçirilir ve alttan somunla sıkılır. Kart, aralayıcının üstüne M3×6 vidayla bağlanır.
- **ESP32 için:** 30 pinli ESP32 DevKit'in montaj delikleri genelde M3'ten küçüktür (~2,5–3 mm). Delikler dar gelirse kartı aralayıcı yerine çift taraflı bant veya 3D baskı bir yuvayla sabitleyin.

### 1.2 Robocombo: hız sensörü ve motor sürücü
Ücretsiz kargo 2000 TL ve üzeri siparişte geçerli.

| Ürün | Adet | Birim | Tutar | Link |
|---|---|---|---|---|
| Kızılötesi hız sensörü modülü (LM393) | 2 | 31,00 | 62,00 | https://robocombo.com/kizilotesi-arduino-hiz-sensoru-modulu |
| TB6612FNG çift motor sürücü | 1 | 123,50 | 123,50 | https://robocombo.com/tb6612fng-cift-motor-surucu-karti |

> **Senaryo B ile birlikte alınacaksa:** Robocombo yerine LM393'ü **Motorobit**'ten (37,44 TL), TB6612'yi **Direnç.net**'ten (85,68 TL) alın. Bu iki site B için zaten sepette olacak, böylece toplam site sayısı 3'te kalır.

### 1.3 Robotistan: ortak elektronik (B ile paylaşılır)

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

### 1.4 Toplam
| | Tutar |
|---|---|
| Robotistan (1.1, 1.1b ve 1.3) | 1.905,62 (ücretsiz kargo) |
| Robocombo (1.2) | 185,50 + kargo |
| **Senaryo A toplamı** | **≈ 2.091 TL + kargo** |
| Yalnızca tahrik kısmı (1.1 ve 1.2) | ≈ 670 TL |

---

## 2. Alternatifler (linkli)

### 2.1 2WD gövde kiti

| Site | Ürün | Fiyat | Stok | Link | Not |
|---|---|---|---|---|---|
| Robotistan | REX 2WD (kırmızı) | 422,79 | Var | https://www.robotistan.com/platforma-cok-amacli-mobil-robot-platformu-turuncu | **Seçilen.** Diski yok |
| Robotistan | REX 2WD (disk ve pil yuvası dahil) | 621,75 | **Yok** | https://www.robotistan.com/2wd-cok-amacli-mobil-robot-platformu | |
| Robotistan | REX 4WD şeffaf | 606,21 | Var | https://www.robotistan.com/4wd-cok-amacli-mobil-robot-platformu-seffaf | 4 motor ve 4 disk |
| Samm | 2WD Tek Katlı Araba Seti | 245,16 | Var | https://market.samm.com/2wd-tek-katli-araba-seti | En ucuzu; diskler dahil görünüyor |
| Robolink | 2WD Robot Araba Kiti | 291,00 | Son 3 adet | https://www.robolinkmarket.com/2wd-robot-araba-kiti | |
| Robocombo | 2WD Araç Şasesi | 308,00 | Var | https://robocombo.com/2wd-arac-sasesi | İçerik listesi yok |
| Direnç.net | 2WD Robot Araba Kiti | 324,36 | Var | https://www.direnc.net/2wd-robot-araba-kit-2wd-smart-car | Disk yazmıyor |
| Motorobit | 2WD Şeffaf Şase Araba Kiti | 374,40 | Var | https://www.motorobit.com/2wd-seffaf-sase-tekerlekli-araba-kiti | İçerik listesi yok |

**Kit yerine parça parça (Robotistan):** Toplam ≈ 273 TL eder, ancak TT motor tutucu dahil değildir.
- 2 adet motor ve teker seti, tanesi 99,48 TL: https://www.robotistan.com/6v-250-rpm-motor-ve-tekerlek-seti
- Gövde plakası, 46,63 TL: https://www.robotistan.com/mini-robot-govdesi
- Sarhoş teker, 27,98 TL: https://www.robotistan.com/sarhos-tekerlek-arduino-robot-araba-projeleri

### 2.2 LM393 yarıklı hız sensörü

| Site | Fiyat | Stok | Link |
|---|---|---|---|
| Robotistan | 46,63 | **Yok** | https://www.robotistan.com/motor-hiz-sensoru-1 |
| Robocombo | 31,00 | Var | https://robocombo.com/kizilotesi-arduino-hiz-sensoru-modulu |
| Motorobit | 37,44 | Var | https://www.motorobit.com/lm393-motor-hiz-sensoru |
| Samm | 42,90 | Var | https://market.samm.com/motor-hiz-sensoru-arduino-speed-modulu-10-mm |
| Samm (2'li) | 127,69 | Var | https://market.samm.com/2-li-motor-hiz-sensoru |
| Direnç.net | 27,54 | **Yok** | https://www.direnc.net/infared-arduino-hiz-sensoru-modulu |

### 2.3 TB6612FNG motor sürücü

| Site | Fiyat | Stok | Link |
|---|---|---|---|
| Direnç.net | 85,68 | Var | https://www.direnc.net/tb6612fng-dc-ve-step-motor-surucu-modulu |
| Robocombo | 123,50 | Var | https://robocombo.com/tb6612fng-cift-motor-surucu-karti |
| Robotistan | 128,70 | **Yok** | https://www.robotistan.com/tb6612fng-step-motor-surucu-dc-motor-sucuru |
| Motorobit | 312,00 | Var | https://www.motorobit.com/cift-motor-surucu-karti-tb6612fng |

> Robotistan'daki DRV8833 (62,80 TL) en fazla 10,8 V ile çalışır; 3S batarya için **uygun değil**.

### 2.4 Sarhoş teker (gerekirse yedek)
Kitte bir adet sarhoş teker var. Yedek gerekirse:
- Robotistan, 27,98 TL: https://www.robotistan.com/sarhos-tekerlek-arduino-robot-araba-projeleri
- Robotistan, 20 mm bilyeli, 96,37 TL: https://www.robotistan.com/metal-bilyeli-sarhos-teker
- Motorobit, 37,44 TL: https://www.motorobit.com/sarhos-tekerlek-metal

### 2.5 Vida ve aralayıcı setleri (tek tek almak yerine)

| Ürün | Fiyat | Stok | Link | Not |
|---|---|---|---|---|
| 200 adet vida seti, bölmeli kutulu | 639,78 | **Yok** | https://www.robotistan.com/200-adet-vida-seti | 10'ar adet M3 dişi-erkek aralayıcı (10, 11, 20, 30 mm), 10'ar adet dişi-dişi aralayıcı (20, 30 mm), 20 adet M3×6 vida, 50 adet M3 somun ve M2.5 parçalar |
| M3 pirinç aralayıcı seti, 300 adet | 856,77 | Var | https://www.robotistan.com/300-adet-m3-altigen-mesafe-burcu | Bu proje için fazla |
| 155 parça aralayıcı seti | 1.021,54 | **Yok** | https://www.robotistan.com/aralayici-set-standoff | |

Hazır setler bu proje için pahalı kalıyor. 1.1b'deki gibi tek tek almak (~214 TL) daha ekonomik.

---

## 3. Teknik notlar

### 3.1 Enkoder montajı ve pin bağlantısı
- **Disk montajı:** TT motorun mili çift taraflı. Disk boştaki mil ucuna takılır, LM393 sensörü yarığı diski saracak şekilde gövdeye sabitlenir.
- **Çözünürlük:** Teker başına turda 20 darbe gelir; 65 mm tekerde bu yaklaşık **10 mm/darbe** demektir. İki kenar birden sayılırsa 40 darbe/tur olur.
- **Yön bilgisi:** Sensör tek kanallı olduğu için **yön ölçülmez**. PCNT'de yalnızca A fazı kullanılır (sol motor GPIO 25, sağ motor GPIO 27); yön PWM komutundan alınır. Bu yüzden başvurudaki B fazı pinleri (GPIO 26 ve 33) bu senaryoda boş kalır.

### 3.2 Hız ölçümü (PID için)
- **Periyot ölçümü:** 250 rpm'de darbe frekansı ~83 Hz. 100 Hz'lik bir kontrol döngüsünde örnek başına 1 darbe bile düşmez, bu yüzden hızı darbe sayarak ölçmek işe yaramaz. Bunun yerine iki darbe arasındaki süreyi ölçün (`esp_timer` veya giriş yakalama).
- **Durma algılama:** Belli bir süre (ör. 200 ms) darbe gelmezse hızı 0 kabul edin.
- **Sahte darbe:** LM393 bir yarıkta birden fazla darbe üretebiliyor. PCNT'nin glitch filtresini açın (ör. 1–5 µs) ya da yazılımda minimum periyot kontrolü yapın.
- **Hata kaynakları:** Bu senaryonun düşük çözünürlüğü ve yön bilgisinin olmaması, sensör füzyonu için kayda değer birer hata kaynağıdır. Bu durum başvurudaki karşılaştırma için de iyi bir malzeme sağlar.

### 3.3 Elektrik
- **Sensör beslemesi:** LM393'ü **3,3 V** ile besleyin; çıkışı o zaman ESP32 için güvenli olur.
- **Motor gerilimi:** TT motor 6 V nominal (ürün sayfasına göre 3–12 V aralığında çalışıyor). 3S batarya (12,6 V) ile kullanırken PWM üst sınırını yazılımda yaklaşık **%50** civarında tutun.
- **TB6612:** VM en fazla 15 V, kanal başına 1,2 A sürekli akım verir. TT motorların akımı 95–160 mA olduğu için fazlasıyla yeterli.
- **ACS712-5A:** Hassasiyeti 185 mV/A. TT motor akımında sinyal yalnızca ~20–30 mV eder ve ESP32 ADC gürültüsü içinde kalır. Sıkışma algılamaya uygundur; hassas ölçüm için INA219 kullanın. ACS712 5 V ile beslenir, çıkışını ADC1 pinlerine (34 ve 35) bağlayın.
- **HC-SR04:** **ECHO çıkışı 5 V'tur**. ESP32'ye bağlamak için gerilim bölücü kullanın (1 kΩ / 2 kΩ).
- **ESP32:** Başvurudaki pin tablosu 30 pinli DevKit'te birebir var. ESP32-S3 kullanılırsa pin tablosunu değiştirmek gerekir, çünkü S3'te GPIO 22–25 yok.
- **Mevcut kompakt L298N:** Testlerde kullanılan kompakt L298N kartı MX1508 tipindeyse yaklaşık 10 V sınırı vardır. Kartın üzerindeki yongayı kontrol etmeden 3S'e bağlamayın.

### 3.4 Listede olmayanlar
- **18650 hücreler:** fiyatlarına bakılmadı.
- **12,6 V şarj adaptörü:** Robotistan'da bulunamadı. İlk aşamada laboratuvardaki ayarlı DC kaynak kullanılabilir.
