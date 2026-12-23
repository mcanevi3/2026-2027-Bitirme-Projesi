---
name: parca-alimi-durumu
description: "Robot süpürge parça alımı — iki senaryo (A: TT+yarıklı enkoder, B: enkoderli motor) ve açık kararlar, 2026-12-09 itibarıyla"
metadata:
  node_type: memory
  type: project
  originSessionId: 2f196c7a-a349-4dd6-a9de-54aa1919ee5c
  modified: 2026-12-09T13:57:24.056Z
---

Robot süpürge bitirme projesi (TÜBİTAK 2209-A, ESP32) için parça alımı araştırıldı; listeler `alım/senaryo_A_...md` ve `alım/senaryo_B_...md` dosyalarında (branch `alim-listesi`, commit 1c082d9). Fiyatlar 2026-12-09 tarihli — tekrar kullanmadan önce stok/fiyat yeniden kontrol edilmeli.

**Why:** Kullanıcı (danışman) iki tahrik alternatifini birden alıp denemek istiyor, site sayısını en aza indirmek önemli (hedef ≤3: Robotistan, Motorobit, Direnç.net).

**How to apply / açık kararlar:**
- Senaryo A: REX 2WD kırmızı kit + 20 yarıklı disk + LM393 (Robotistan'da stok yok → Robocombo/Motorobit). Kuadratür için motor başına 2 LM393 (94,5° aralık) önerildi; kullanıcı henüz 4 sensöre karar vermedi.
- Senaryo B motoru belirsiz: JGB37-520 110/333/530 rpm enkoderli her yerde stok dışı. Değerlendirilen alternatifler: Motorobit "12V Encoderli DC Motor" (80 rpm, 36:1, tork belirtilmemiş — önce 1 adet test önerildi), JGA25-370 100 rpm (enkodersiz, AS5600 gerekir), N20 (zayıf). Kullanıcıdan karar bekleniyor.
- Senaryo B dosyasına bu alternatif motorlar henüz eklenmedi (teklif edildi, onay yok).

**2026-12-10 güncelleme:** Amazon'dan (B0HDZRKRTZ) gelen sensör LM393 yarıklı optik sensör + 20 yarıklı disk (Senaryo A tipi, tek kanal, yön yok). Kart: Boardoza PULSE S32-S3 (ESP32-S3-WROOM-1, RGB LED IO3). Sensör DO → IO42, VCC → 3V3. Test kodu `test1/03_yarikli_enkoder_web/` (Wi-Fi AP + web sayacı).
