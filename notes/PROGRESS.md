# PROGRESS.md

Proje ilerleme günlüğü. En yeni kayıt en üstte. Her task tamamlandığında buraya bir kayıt eklenir: ne yapıldı, hangi kararla, neyin **doğrulanmadığı**.

## 2026-12-07 — Fork, doküman düzeni

Kullanıcı: "ana repoyu private forklayıp yaptıklarımızı oraya pushlayalım".
- GitHub public bir repo'nun private fork'una izin vermiyor → kullanıcı **public fork**'u seçti (`RedLighterr/uv-k1-k5v3-firmware-custom`). Remote'lar: `origin` = fork, `upstream` = armel.
- Dokümanlar repo dışından (`TELSIZ/CLAUDE.md`, `TELSIZ/docs/`) repo içine taşındı: `CLAUDE.md` kökte, diğerleri `notes/` altında. `docs/` adı kullanılmadı çünkü upstream `.gitignore` `/docs`'u dışlıyor.
- Doküman yapısı kullanıcının başka bir projesinden (SDK-Infrastructure-Dashboard) esinlendi: task başında PROGRESS/TODO okuma kuralı, "ÇOK ÖNEMLİ" bölümleri, commit kuralı (yalnızca istenince; mesajda Claude/AI ibaresi yok), `notes/WORKFLOW.md`.
- `v6.3.0-work` dalı commit'lenip fork'a push'landı.

## 2026-12-07 — Başlangıç: repo inceleme ve ilk iskelet app

- `armel/uv-k1-k5v3-firmware-custom` clone'landı. `main` v7.0.0'da olduğu için `v6.3.0` tag'inden **`v6.3.0-work`** dalı açıldı (cihazdaki firmware Labs v6.3.0).
- Overlay app sistemi incelendi → [OVERLAY_NOTLARI.md](OVERLAY_NOTLARI.md).
- İlk iskelet: `App/apps/rssimeter/` (`RSSI Meter` v0.1, API min 3, asset yok). Ekran: RX frekansı (`draw_frequency`), dBm, bar + peak işareti. Tuşlar: MENU peak reset, EXIT/PTT çıkış. `foxhunt` app'i referans alındı.
- Docker Desktop kapalıydı, başlatıldı. `./compile-app.sh rssimeter` çalıştırıldı; ilk seferde `uvk1-uvk5v3` imajı build ediliyor (uzun sürüyor).

**Kararlar**
- App'ler v6.3.0 kaynaklarıyla derlenir (kurulu firmware ile ABI uyumu); `main`'e geçilmez.
- İlk hedef radyo aracı; şablon olarak asset kullanmayan sade bir app.

**Doğrulanmadı**
- `rssimeter` derlemesi (sonuç bekleniyor), boyutu, cihazda çalışması.
- Radyoya yükleme yöntemi (UV Studio varsayımı).
