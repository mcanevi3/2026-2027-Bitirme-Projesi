# 2026-2027-Bitirme-Projesi
Lisans bitirme projesi

# 23.11.2026 Hafta 1
WiFi modülü ve motor çalıştırılacak

# 30.11.2026 Hafta 2 
LED ile Web sunucu kısmı için basit kod yazıldı
Bir dahaki toplantıya motor sürücü çalıştırılacak ve web kısmı araştırlacak, javascript ile neler yapılabiliyor? Hazır kütüphaneler destekleniyor mu?

# Kablosuz kod yükleme: ota.py
OTA (Over-The-Air, havadan/kablosuz güncelleme), ESP32'ye USB kablosu takmadan Wi-Fi üzerinden yeni kod yüklemektir. `ota.py` tek dosyalık bir araçtır, Arduino IDE'yi açmadan kodu derler ve robota yükler. Yalnızca Python standart kütüphanesini kullanır, macOS ve Windows'ta çalışır (Windows'ta `python` bulunamazsa `py ota.py` kullanın).

## Gereksinimler
- Python 3 ve Arduino IDE 2.x kurulu olmalı (derleme için IDE'nin içindeki `arduino-cli` kullanılır; bulunamazsa `--cli <yol>` verin).
- İlk yükleme USB ile yapılmalı. Karta OTA kodunu içeren taslak (örneğin `ver3/main_wifi`) bir kez USB ile yüklenir.
- Bilgisayar robotun Wi-Fi ağına ("Vacuum Cleaner") bağlı olmalı. Robotun adresi 192.168.4.1'dir.
- Güvenlik duvarı sorarsa Python'a izin verin, yoksa robot dosyayı almak için bilgisayara bağlanamaz.
- Yüklemeden önce tekerlekleri yerden kaldırın. Bilgisayar ağa bağlanınca robot 2 sn hareket ediyor.

## Kullanım örnekleri
| Komut | Ne yapar |
|---|---|
| `python ota.py` | En yeni `ver*/` taslağını derler ve robota yükler |
| `python ota.py ver3/main_wifi` | Belirtilen taslak klasörünü derler ve yükler |
| `python ota.py --compile-only` | Yalnızca derler, yüklemez (kodun derlendiğini kontrol etmek için) |
| `python ota.py --last` | Derleme yapmadan son başarılı derlemeyi (`build/last_firmware.bin`) yükler |
| `python ota.py --bin dosya.bin` | Hazır bir `.bin` dosyasını derlemeden yükler |
| `python ota.py --ip 192.168.4.1 --password vacuum12` | Robot adresini ve OTA şifresini elle verir (varsayılanlar bunlardır) |
| `python ota.py --cli <yol>` | `arduino-cli` programının yolunu elle verir |

## Notlar
- Derleme çıktıları `build/` klasörüne yazılır ve `.gitignore` içindedir. Kodu değiştirdiyseniz `--last` yerine normal `python ota.py` çalıştırın, çünkü `--last` son derlemeyi yükler.
- OTA şifresi (`OTA_PASS`, taslakta) ile `ota.py` içindeki şifre aynı olmalı.
- Sonraki her sürümde `ArduinoOTA.begin()`, `ArduinoOTA.handle()` ve Wi-Fi erişim noktası kodu kalmalı. Bunlar silinirse kablosuz yükleme kaybolur ve yeniden USB gerekir.
- Yükleme bitince robot yeniden başlar, Wi-Fi birkaç saniye kopup geri gelir.
- Kod hata verip robotu kilitlerse kurtarmak için USB kablosu gerekir.

# ver4/robot_remote.py 
Grafik arayüz ile wifi üzerinden haberleşen python programı