# TODO.md

Yapılacaklar listesi. Task tamamlanınca `[x]` yap ve [PROGRESS.md](PROGRESS.md)'ye tarihli kayıt ekle; tamamlananlar birikirse en alttaki "Tamamlanan"a taşı.

Durum: `[ ]` açık · `[~]` devam ediyor · `[x]` bitti

## Şimdi

- [ ] **APRS Link** (RX+TX handoff köprüsü) — plan: [APRS_LINK_PLAN.md](APRS_LINK_PLAN.md)
  - [x] Açık soruları netleştir (2026-12-07: süresiz bekle, zamanlayıcı kaldırılır, ayar ekranında gönderim kalır)
  - [x] Faz 0: kopyala + yeniden adlandır (`aprslink`, `aprslinktx`, `aprslinked`, `aprslink_profile.h`) — derlendi, kullanıcı cihazda doğruladı (2026-12-07)
  - [x] Faz 1: Link TX gönder-ve-dön — derlendi (3104 B), ayar modu kullanıcı tarafından cihazda doğrulandı (2026-12-07); gönder modu Faz 2'deki Link'le test edilecek
  - [x] Faz 2: Link tuşlar + kanal erişimi + sonuç kapsülleri — cihazda çalışıyor (2026-12-07)
  - [x] Faz 3: cihaz testi — genel akış çalışıyor (2026-12-07). Bilinen sorun: PTT basılı tutunca bazen çift gönderim. Koruma denendi, işe yaramadı, kullanıcı isteğiyle kaldırıldı ve sorun kabul edildi.
  - [x] "YCE fix" etiketi — kullanıcı cihazda doğruladı (2026-12-07)
  - [x] Faz 4: app README'leri (İngilizce; ana kılavuz `aprslink/README.md`), sürüm 0.1'de kaldı (2026-12-07)
  - [x] GitHub Release `aprslink-v0.1` (pre-release, `APRSLink-v0.1.zip`) — 2026-12-07
- [~] **CSS Finder** (CTCSS/DCS tespit, yalnızca alım) — 2816 B; kalan cihaz testleri:
  - [x] CTCSS'li sinyal tespiti (kullanıcı: "çok iyi çalışıyor", 2026-12-07)
  - [ ] DCS'li bir sinyal: `D023N` + `= D047I`
  - [ ] `MENU` (RX+TX) ve `*` (sadece TX) → ana ekranda VFO'nun tonu doğru mu
  - [ ] `1` hoparlör, `2` temizle, UP/DOWN seçim (K1: LEFT/RIGHT)
- [~] **CSS Finder tarama modu + okunur panel** — plan: [CSS_FINDER_SCAN_PLAN.md](CSS_FINDER_SCAN_PLAN.md); tarama **ayrı app: CSS Scan**
  - [x] Faz 1: asset altyapısı + sayfalı büyük fontlu panel (çerçeveli hücre, 1 px boşluk, sayfa okları) — cihazda doğrulandı (3084 B + 126 B asset, 2026-12-07)
  - [x] Faz 2 + 3: **CSS Scan** (`App/apps/cssscan`) — menü, aralık girişi, tarama motoru; 4084 B, host testleri temiz (2026-12-07)
  - [ ] CSS Scan cihaz testi (4. tur: eşik = squelch seviyesi, yanlış duruşta 0.4 s): boşta takılıyor mu, PMR 446.00625–446.19375 / 12.5k taraması, hız, PTT ile başlıyor mu, sinyalde duruyor mu, ton listeye frekansıyla giriyor mu, 2 s sonra devam, `3`/`9`, menüden Start/End/Step, `MENU`/`*` ile VFO frekans + ton
  - [ ] Faz 4: hızlı tarama eşiği/doğrulaması cihazda — boşta gereksiz duruyor mu, zayıf sinyal kaçıyor mu
- [~] **CSS Finder RL** (CSS Finder + röle tetik testi) — 3732 B; kalan cihaz testleri:
  - [ ] **Röle tetik testi:** önce ikinci telsizde CSS Finder açıkken simplex'te ofset ayarlı test → yayında doğru ton var mı (MIC açık ve kapalı); sonra gerçek rölede `RPT OPEN` / `No reply`; `NO OFFSET` engeli; 10 s sınırı
  - [x] `CSS FIND RL` başlığı ve CSS Finder ile yan yana kurulum (kullanıcı: "çalışıyor", 2026-12-07)
- [ ] `build/Apps/RSSIMeter.app`'i radyoya yükleme yöntemini doğrula
      (aday: UV Studio — https://armel.github.io/uvstudio/ ; firmware tarafı UART komutları `0x0730–0x0736`)
- [ ] App'i K1 mini'de dene: ekran yerleşimi, tuşlar (K1'de UP/DOWN yerine LEFT/RIGHT olabilir → `nav_dir`), RSSI değerleri mantıklı mı

## Sonra

- [ ] Hangi radyo aracını yapacağımıza karar ver (fikir havuzundan)
- [ ] Kalibrasyon yedeği: UV Studio ile calibration dump al (yoksa) — **repo'ya koyma** (fork public)

## Fikir havuzu (radyo araçları)

- RSSI meter'ı geliştir: geçmiş grafiği, S-metre, sesli sinyal göstergesi
- Basit kanal/frekans tarayıcı (RSSI eşiğine göre)
- BK4819 register görüntüleyici / düzenleyici (debug aracı)
- ~~CTCSS/DCS tespit aracı~~ → CSS Finder
- **DTMF / SelCall Decoder** (yalnızca alım): BK4829'un donanım dedektörüyle (REG_24 DTMF/SelCall modu, bkz. `App/driver/bk4829.c` `BK4819_EnableDTMF`) kanaldaki DTMF kodlarını ve ZVEI/CCIR 5-ton çağrılarını zaman damgasıyla listele. Upstream'de alım tarafı yok (ToneCall yalnızca gönderiyor)
- **Range Test** (ping-pong bağlantı testi + gidiş-dönüş süresinden mesafe deneyi) — plan: [RANGE_TEST_PLAN.md](RANGE_TEST_PLAN.md). ⚠️ İki telsiz de yayın yapar; önce Faz 0 kararları
- **Anten hesaplayıcı**: frekanstan λ/4, λ/2, 5/8 boy (hız faktörüyle), J-pole/dipol ölçüleri; upstream `resistor` gibi saf hesap aracı, TX/register yok

## Bizim app'ler

| Klasör | Ad (`APP_NAME`) | Sürüm | Durum | Not |
|---|---|---|---|---|
| `App/apps/rssimeter` | RSSI Meter | 0.1 | derlendi (532 B), cihazda denenmedi | frekans + dBm + bar + peak; asset yok |
| `App/apps/aprslink` | APRS Link | 0.1 | MENU/PTT gönderim + kanal bekleme + 0 ayar + "YCE fix"; 4020 B (76 B boş) | [APRS_LINK_PLAN.md](APRS_LINK_PLAN.md) |
| `App/apps/aprslinktx` | APRS Link TX | 0.1 | gönder-ve-dön + EXIT → Link, zamanlayıcı yok + "YCE fix"; 3144 B | profil bu app'in asset'inde |
| `App/apps/cssfinder` | CSS Finder | 0.1 | CTCSS/DCS tespit + liste + VFO'ya yaz + sinyalde arka ışık + hoparlör ikonu + F tuş haritası; yalnızca alım; 3084 B + 126 B asset (okunur panel); host testleri `test/run.sh`; tespit cihazda çalışıyor | README'de kullanım |
| `App/apps/cssfinderrl` | CSS Finder RL | 0.1 | CSS Finder + röle tetik testi (PTT, 4/6 ton, 3 mikrofon); 3732 B; `c872655d`'den ayrıldı | README'de kullanım |
| `App/apps/cssscan` | CSS Scan | 0.1 | aralık tarama (PTT tetik, hızlı RSSI tarama, 10 Hz giriş) + CTCSS/DCS tespit + listede frekans + VFO'ya frekans+ton + `0` menü + `3`/`9` atla/kilitle; 4096 B (0 B boş) + 582 B asset; host testleri `test/run.sh`; 1. cihaz turunda RSSI sabit/oto-başlama bulundu, düzeltildi | README'de kullanım |
| `App/apps/aprslinked` | APRS Link Ed | 0.1 | Edit kopyası + "YCE fix"; 3396 B | proxy hedefi `APRS Link TX` |

## Tamamlanan

- [x] Repo clone + `v6.3.0-work` dalı (2026-12-07)
- [x] Overlay app altyapısını inceleme (2026-12-07)
- [x] `rssimeter` iskelet kaynakları (2026-12-07)
- [x] CLAUDE.md + `notes/` doküman seti (2026-12-07)
- [x] Public fork (`RedLighterr`) + push (2026-12-07)
- [x] Fork'un varsayılan dalı → `v6.3.0-work` (2026-12-07)
