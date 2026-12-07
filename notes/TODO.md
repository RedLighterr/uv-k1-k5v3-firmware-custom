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
- [~] **Deep Delve** cihaz testi:
  - [x] İlk tur (kullanıcı, 2026-12-07): yukarı/aşağı ters → düzeltildi; her adımda tüm ekran kayınca ghosting göz yoruyor → ölü bölgeli kamera
  - [ ] Ölü bölgeli kamera ghosting'i yeterince azaltıyor mu
  - [ ] Ses: `1` aç/kapa, başlık/zindan/ölüm melodileri, efektler; çıkışta telsiz alıcısı geri geliyor mu (squelch açılınca ses)
  - [ ] Sprite'lar okunuyor mu, merdiven, ölüm → kayıt, EXIT sonrası devam; denge (çok mu zor/kolay)
- [~] **FPS Test** cihaz testi:
  - [x] `max`ta blit **12 ms**; blok belirgin izli (~3 blok boyu iz) → sınır LCD'nin tepkisi (kullanıcı, 2026-12-07)
  - [x] `max` fps: **83** (≈ 12,05 ms/kare; çizim + tuş okuma blit'e göre ihmal edilebilir) (kullanıcı, 2026-12-07)
  - [ ] Tepki süresi ölçümü: Frame 100 ms + Step 9 → izdeki kopya sayısı × 100 ms
  - [ ] Tuş tekrarı, menüde rakam girişi, ayar kaydı
- [x] **Melody** + **Melody 2** cihazda çalışıyor (kullanıcı, 2026-12-07), commit `0deccf5c`. Açık kalan: notalar sayfayla birebir mi (belirsiz ölçüler PROGRESS.md'de)
- [ ] **Melody 1–3** çok şarkılı + pencereli çalarla yeniden derlendi (2972 B): tek şarkıda liste atlanıyor mu, EXIT çıkıyor mu; Melody 3 ilk kez denenecek
- [x] **Moonlight 3** Melody Box'ta cihazda çalışıyor (kullanıcı, 2026-12-08)
- [x] **Melody Box** (Melody 1, Melody 2, Moonlight 3) cihazda çalışıyor (kullanıcı, 2026-12-08)
- [x] **Med Cezir** (Melody Box 4. şarkı, keman gibi legato + vibrato) cihazda çalışıyor (kullanıcı, 2026-12-08)
- [x] **Neyim Var Ki** (Melody Box 5. şarkı, melodi 48 ölçü) cihazda çalışıyor (kullanıcı, 2026-12-08)
- [ ] Kullanıcı onaylarsa: Ay Işığı 3. bölümün **tamamı** (200 ölçü, PDF s. 4–10'un OMR'ı) ayrı app; tekrarlar ve repriz için asset'te ölçü/blok tekrar biçimi gerekebilir (3840 B sınırı)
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
| `App/apps/delve` | Deep Delve | 0.1 | 3984 B (**112 B boş**) + 739 B asset; host testleri temiz; ilk cihaz turu yapıldı | sıra tabanlı zindan oyunu: seviye/XP, HP/ATK/DEF, 8 canavar, iksir/silah/zırh/altın, 8×8 sprite + ölü bölgeli kamera, kat tohumdan üretiliyor, 16 B kayıt = merdiven checkpoint'i, ölünce son kayıt, müzik + efekt (`lib/music.h`, `1` aç/kapa, kapalı başlar). Yeni özellik için yer yok: ayrı app (handoff) ya da sıkıştırma |
| `App/apps/lib` | — | — | ortak kaynak kütüphanesi | `music.h` (kesintisiz müzik + efekt), `music_assets.py`; `melody_player.h` + `melody_assets.py` (melodi app'lerinin ortak çaları + nota yazımı); kurallar `lib/README.md` |
| `App/apps/fpstest` | FPS Test | 0.1 | 1788 B; cihazda kısmen denendi (`max` 83 fps, blit 12 ms) | her karede kayan blok, kare süresi ms ayarı (`cycles_48mhz` ile), ölçülen fps + blit süresi; LCD'nin gerçek sınırını görmek için. Sonraki adım (istenirse): ekran SPI bölücüsü 64 → 16/8 denemesi |
| `App/apps/melody` | Melody | 0.1 | 2972 B + 419 B asset; tek şarkılı sürüm cihazda çalışıyor | nota sayfasından transkript melodi (32 ölçü, 170 nota) + kayan piano roll; tempo/loop; çalar `lib/melody_player.h`, şarkı `gen_assets.py` `BARS` |
| `App/apps/melody2` | Melody 2 | 0.1 | 2972 B + 417 B asset; tek şarkılı sürüm cihazda çalışıyor | gitar solosu tab'ından (33 ölçü, ♩=120, 162 nota): bend ½/tam, vibrato, legato; aynı çalar |
| `App/apps/melody3` | Melody 3 | 0.1 | 2972 B + 417 B asset, cihazda denenmedi | Melody 2'nin efektsiz hâli: notalar `melody2/gen_assets.py`'den okunup bayraklar siliniyor (tek kopya) |
| `App/apps/melodybox` | Melody Box | 0.1 | 3052 B + 2969 B asset; cihazda çalışıyor | Melody 1–2 + Moonlight 3 (Beethoven, 3. bölüm serimi, 64 ölçü, `moonlight.py`) + Med Cezir (akorlardan keman gibi legato çizgi, `medcezir.py`) + Neyim Var Ki (piyano notasından, `neyimvarki.py`) tek app'te, listeden seçmeli; en fazla 13 şarkı, asset alanı (2 B/nota) sınırlıyor |
| `App/apps/aprslinked` | APRS Link Ed | 0.1 | Edit kopyası + "YCE fix"; 3396 B | proxy hedefi `APRS Link TX` |

## Tamamlanan

- [x] Repo clone + `v6.3.0-work` dalı (2026-12-07)
- [x] Overlay app altyapısını inceleme (2026-12-07)
- [x] `rssimeter` iskelet kaynakları (2026-12-07)
- [x] CLAUDE.md + `notes/` doküman seti (2026-12-07)
- [x] Public fork (`RedLighterr`) + push (2026-12-07)
- [x] Fork'un varsayılan dalı → `v6.3.0-work` (2026-12-07)
