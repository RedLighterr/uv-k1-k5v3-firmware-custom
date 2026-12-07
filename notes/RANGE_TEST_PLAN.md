# Range Test — plan

İki telsizde aynı app açık. A'da PTT'ye basılınca A **ping** gönderir, B hemen **pong** ile cevap verir. A ekranında iki yönlü bağlantı kalitesini gösterir. Deneysel kısım: gidiş-dönüş süresinden **mesafe** ölçmek.

Durum: plan. Kod yazılmadı. (2026-12-07)

> ⚠️ **Yayın yapan app.** İki telsiz de yayın yapar. Frekans, güç ve mod lisansa ve mevzuata uygun olmalı; sorumluluk kullanıcıda. Kod yazılmadan önce Faz 0'daki kararlar alınacak.

## Hedefler

1. **Bağlantı testi (kesin hedef):** A→B ve B→A RSSI, paket kaybı, gidiş-dönüş süresi. Anten ve menzil denemeleri için.
2. **Mesafe ölçümü (deney):** gidiş-dönüş süresinden mesafe. Çalışıp çalışmadığını ölçerek öğreneceğiz. Çalışmazsa app yine de 1. hedefle işe yarar.

## Fizik ve beklenti

- Işık 1 µs'de 300 m gider. Gidiş-dönüşte **1 µs hata = 150 m mesafe hatası**. 1 km mesafe → 6,67 µs gidiş-dönüş.
- Saat sorun değil: `cycles_48mhz` çözünürlüğü ~21 ns.
- Sorun zaman damgasının **ne kadar kesin** alındığı. Yöntemlere göre beklenti:

| Yöntem | Tek ölçüm belirsizliği (tahmin) | Mesafe hatası | Not |
|---|---|---|---|
| FSK paket sonu (BK4829 modemi, 1200 bps, bit = 833 µs) | 50–100 µs | ±7–15 km | 1000 ölçüm ortalaması belirsizlik rastgeleyse ~±0,5 km |
| **Ton fazı** (yazılımla, 9,6 kHz örnekleme) | teorik 0,3–1 µs | teorik ±50–150 m | Ses zincirinin kararlılığına bağlı, bilinmiyor |
| RSSI'dan yol kaybı | — | ±2–3 kat | Zaman ölçümü değil, kaba tahmin |

Tablodaki değerler tahmin, ölçülmedi. Faz 2 ve Faz 3'teki deneyler bunları gerçek değerlerle değiştirecek.

## Bilinen gerçekler (kaynaktan)

- v6.3.0 = API level 3, **APP_CAP_BEAM2**: `beam_send` / `beam_rx` / `beam_rx_poll` **NULL**. FSK modemi app kendisi `bk_read`/`bk_write` ile sürüyor. Register dizileri BEAM app'inin asset'inde (`App/apps/beam/gen_assets.py`, `0x72 = 0x3065` → 1200 baud).
- `beam_prepare` sabit bir kanala ayarlıyor (400 MHz bandı, `DEFAULT_FREQ`, dar bant, düşük güç; `app_overlay.c:381`). **Bunu kullanmayacağız**: frekansı kullanıcı VFO'da seçecek (APRS TX gibi `tx_freq` / `tx_prepare`).
- `af_capture_open/sample/close`: RX sesi (PA4) tek tek ADC okumasıyla. APRS RX bunu `cycles_48mhz` ile zamanlayarak 9,6 kHz'de örnekliyor (`aprsrx_app.c:55`, `CYC_PER_SAMPLE = 5000`). Örnekleme anını biz belirlediğimiz için her örneğin zamanı biliniyor.
- Ton gönderimi: `tx_tone(hz)`, `tx_mute`, `tx_carrier`, `tx_prepare`; ton üreteci BK4829'da (REG_71 frekans). APRS TX AFSK'yı bu yolla üretiyor.
- **İşlemci saatinin kaynağı belirsiz:** `Core/Src/main.c:70` "Bootloader has setup clock for us". Dahili RC osilatörse (HSI) hata ±%1 mertebesinde olabilir. 30 ms bekleme süresinde %1 hata 300 µs eder, yani 45 km. Kristalse birkaç ppm, sorun değil. **Ölçülecek** (Deney 1).
- BK4829'un kendi kristali var (26 MHz). Ürettiği ton frekansı kristal doğruluğunda. Bu ton, işlemci saatini kalibre etmek için referans olarak kullanılabilir.

## Mimari

**Tek app, iki rol:** açılışta herkes **dinleyici (B)**. PTT'ye basan o anlık **sorgulayıcı (A)** olur. İki telsizde de aynı `.app`.

### Ping-pong akışı

```
A: [PTT] → TX: ping (seq, çağrı işareti) [+ ton bloğu, Faz 3]
B:          RX: ping'i al, t_rx (B saati) + RSSI kaydet
B:          bekle D (sabit, ~30 ms) → TX: pong (seq, B'nin RSSI'ı, ölçülen D, saat düzeltmesi) [+ ton bloğu]
A:          RX: pong'u al, t_rx (A saati) + RSSI kaydet
A:          RTT = (t_rx_A − t_tx_A) − D_B
```

- **B kendi bekleme süresini ölçer ve pong'a yazar.** Böylece B'deki yazılım gecikmesi ve RX→TX geçişi hesaptan düşer. UWB çiplerindeki "two-way ranging" ile aynı fikir.
- **Sabit gecikmeler** (çip içi işlem, ses filtreleri, PA'nın açılması) iki telsiz yan yana iken ölçülür ve kaydedilir: **0 m kalibrasyonu** (`cfg_save`).
- **Saat hatası:** her telsiz, karşı tarafın tonunun frekansını kendi saatiyle ölçer. Ton kristalden üretildiği için bu ölçüm işlemcinin saat hatasını ppm cinsinden verir. Yeterli olmazsa: **DS-TWR** (çift taraflı, 3 mesaj: A→B→A→B). Saat farkını birinci dereceden yok eder.
- **Amatör kimlik:** ping/pong içinde `boot_callsign` taşınabilir.

### Ton fazı ile hassas zaman (Faz 3, "başka yol")

Paket sonuna göre zaman ölçmek kaba kalıyor, çünkü bit süresi 833 µs. Bunun yerine:
1. Paketin hemen ardından gönderen, örneğin 100 ms'lik **saf bir ton** yollar (ör. 1500 Hz, periyot 667 µs).
2. Alan taraf bu tonu `af_capture` ile 9,6 kHz'de örnekler; her örneğin zamanı `cycles_48mhz` ile biliniyor. Tona I/Q korelasyonu (tek frekanslı DFT / Goertzel) uygulanır ve **faz** bulunur. Faz, tonun varış zamanını periyodun kesri olarak verir.
3. Periyot belirsizliği (667 µs'nin katları), paket sonundan gelen kaba zamanla çözülür. Kaba zamanın hatası (±100 µs) yarım periyottan (333 µs) küçük olduğu için yeterli.
4. Aynı tondan **frekans** da ölçülür → saat kalibrasyonu bedavaya gelir.

Teorik kesinlik (tek frekanslı faz kestirimi): 100 ms, 960 örnek, ~20 dB SNR → σ_faz ≈ 3 mrad → **~0,3 µs**. Gerçekte bunu bozacak şeyler deneylerle görülecek:
- **Ton üretecinin başlangıç fazı** sabit mi, rastgele mi? Rastgeleyse gönderen kendi tonunun fazını bilemez ve yöntem çöker. Olası çare: TX sırasında yerel geri besleme (`BK4819_EnterDTMF_TX(bLocalLoopback)` gibi) ile kendi tonunu dinlemek. Araştırılacak.
- Ses zincirinin gecikmesi (FM demodülatör, de-emphasis, filtreler) sinyal seviyesine, frekans kaymasına ve sıcaklığa göre değişiyor mu?
- Çok yollu yayılım (yansımalar): şehirde gecikmeyi uzatır, mesafe olduğundan büyük çıkar.

### Boyut (4 KiB)

FSK modem register dizileri, ton TX, örnekleme, Goertzel ve ekranın hepsi tek app'e sığmayabilir. Seçenekler:
- Register dizileri ve metinler asset'e (BEAM gibi).
- Gerekirse ikiye bölmek: **Range Test** (bağlantı testi, Faz 1–2) ve **Range Lab** (ton fazı ve mesafe, Faz 3–4). CSS Finder / CSS Scan ayrımında olduğu gibi.

## Ekranlar (taslak)

```
RANGE TEST        [bat]      ← A ekranı
A>B  -92 dBm  ######
B>A  -88 dBm  #######
47/50  94%   seq 50
RTT 31.142 ms
PTT ping  1 oto  2 sifirla
```

- **Deney ekranı** (bir tuşla geçilir): N, RTT ortalama, σ, min, max (µs); saat düzeltmesi (ppm); Faz 3'ten sonra ton fazı zamanı.
- **Mesafe ekranı** (Faz 4): `~1.2 km ±0.4` (N ölçüm ortalaması); 0 m kalibrasyonu tuşu.
- B ekranı: son ping'in RSSI'ı, karşı tarafın çağrı işareti, sayaç.

## Fazlar

### Faz 0 — kararlar (kod yok)
- [ ] Hangi bant ve frekans? (Amatör UHF/VHF, çağrı işaretiyle mi?)
- [ ] Güç: düşük güç yeterli mi?
- [ ] İkinci telsiz hangisi, onda da Labs v6.3.0 var mı? (App iki cihazda aynı sürümle derlenmeli)
- [ ] Otomatik mod (her X saniyede bir ping) olsun mu? Olacaksa tekrar aralığı ve üst sınır.

### Faz 1 — bağlantı testi (ping-pong)
- [ ] BEAM'in FSK TX/RX register dizilerini incele, app'e uyarla (`beam_app.c`, `gen_assets.py`)
- [ ] VFO frekansında TX/RX (BEAM'in sabit kanalı değil)
- [ ] Paket: magic, sürüm, tür (ping/pong), seq, çağrı işareti, B'nin RSSI'ı, B'nin bekleme süresi (cycles), CRC (çipin)
- [ ] B rolü: dinle → pong; A rolü: PTT → ping → pong bekle (zaman aşımı ~500 ms)
- [ ] Ekran: iki yönlü RSSI, kayıp, ham RTT
- [ ] Cihaz testi: yan yana, sonra 100 m+

### Faz 2 — Deney 1: zaman belirsizliği ve saat
- [ ] RTT istatistiği ekranı (N, ortalama, σ, min, max)
- [ ] Yan yana 200+ ping: **σ kaç µs?** Paket sonu yöntemi gerçek belirsizliği
- [ ] İşlemci saat hatası: karşı tarafın tonunu kendi saatinle ölç (ppm). HSI mi kristal mi, buradan anlaşılır
- [ ] **Karar noktası:** σ ve saat hatasına göre Faz 3'e geç / mesafeyi bırak

### Faz 3 — Deney 2: ton fazı
- [ ] Paket arkasına ton bloğu (TX)
- [ ] RX: 9,6 kHz zamanlı örnekleme + Goertzel → faz ve frekans
- [ ] Ton üretecinin başlangıç fazı tekrarlanabilir mi? (yan yana, 100 ping'te faz dağılımı)
- [ ] Ses zinciri gecikmesi RSSI ile değişiyor mu? (zayıflatıcı/uzaklaştırma ile)
- [ ] Yan yana σ (µs) → beklenen mesafe kesinliği

### Faz 4 — mesafe modu (deneyler olumluysa)
- [ ] 0 m kalibrasyonu (yan yana) → `cfg_save`
- [ ] Saat düzeltmesi (ton frekansıyla ya da DS-TWR)
- [ ] N ölçüm ortalaması, ± belirsizlik gösterimi
- [ ] Saha testi: haritadan ölçülmüş bilinen mesafeler (ör. 0 / 250 / 500 m / 1 / 2 km), açık alanda görüş hattı

### Yedek yol — RSSI ile kaba mesafe
- Yol kaybı modeli: 10 m'de referans RSSI kalibre edilir, `d = 10 m · 10^((RSSI_ref − RSSI)/(10·n))` (n ≈ 2–3,5).
- Yansıma ve engellerden dolayı ±2–3 kat hata. Ucuz olduğu için Faz 1'e "≈" etiketiyle eklenebilir.

## Elenen fikir

- **RF taşıyıcı fazı ile ölçüm** (Bluetooth Channel Sounding benzeri, cm seviyesi): her iki yönde taşıyıcı fazının ölçülmesi gerekir. BK4829 RX/TX geçişinde PLL yeniden kilitlendiği için faz sürekliliği yok; FM alıcı taşıyıcı fazını vermiyor. Pratikte yapılamaz.

## Açık sorular

- BEAM FSK modeminin "paket alındı" kesmesi ne kadar sabit bir anda geliyor? (Faz 2 ölçecek)
- Ton üretecinin fazı (Faz 3 ölçecek)
- İşlemci saatinin kaynağı (Faz 2 ölçecek)
- 4 KiB'a sığma; tek app mi, iki app mi?
