# TODO.md

Yapılacaklar listesi. Task tamamlanınca `[x]` yap ve [PROGRESS.md](PROGRESS.md)'ye tarihli kayıt ekle; tamamlananlar birikirse en alttaki "Tamamlanan"a taşı.

Durum: `[ ]` açık · `[~]` devam ediyor · `[x]` bitti

## Şimdi

- [~] `rssimeter` iskelet app'ini Docker'da derle (ilk `uvk1-uvk5v3` imaj build'i sürüyor)
- [ ] `build/Apps/RSSIMeter.app`'i radyoya yükleme yöntemini doğrula
      (aday: UV Studio — https://armel.github.io/uvstudio/ ; firmware tarafı UART komutları `0x0730–0x0736`)
- [ ] App'i K1 mini'de dene: ekran yerleşimi, tuşlar (K1'de UP/DOWN yerine LEFT/RIGHT olabilir → `nav_dir`), RSSI değerleri mantıklı mı

## Sonra

- [ ] Hangi radyo aracını yapacağımıza karar ver (fikir havuzundan)
- [ ] Kalibrasyon yedeği: UV Studio ile calibration dump al (yoksa) — **repo'ya koyma** (fork public)
- [ ] Fork'ta varsayılan dalı `v6.3.0-work` yapmayı değerlendir (GitHub'da açınca bizim işimiz görünsün)

## Fikir havuzu (radyo araçları)

- RSSI meter'ı geliştir: geçmiş grafiği, S-metre, sesli sinyal göstergesi
- Basit kanal/frekans tarayıcı (RSSI eşiğine göre)
- BK4819 register görüntüleyici / düzenleyici (debug aracı)
- CTCSS/DCS tespit aracı

## Bizim app'ler

| Klasör | Ad (`APP_NAME`) | Sürüm | Durum | Not |
|---|---|---|---|---|
| `App/apps/rssimeter` | RSSI Meter | 0.1 | iskelet, derleniyor | frekans + dBm + bar + peak; asset yok |

## Tamamlanan

- [x] Repo clone + `v6.3.0-work` dalı (2026-12-07)
- [x] Overlay app altyapısını inceleme (2026-12-07)
- [x] `rssimeter` iskelet kaynakları (2026-12-07)
- [x] CLAUDE.md + `notes/` doküman seti (2026-12-07)
- [x] Public fork (`RedLighterr`) + push (2026-12-07)
