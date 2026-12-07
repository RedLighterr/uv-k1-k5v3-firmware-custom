# PROGRESS.md

Proje ilerleme günlüğü. En yeni kayıt en üstte. Her task tamamlandığında buraya bir kayıt eklenir: ne yapıldı, hangi kararla, neyin **doğrulanmadığı**.

## 2026-12-07 — APRS RX+TX birleştirme incelemesi ve planı (APRS Link)

Kullanıcı: APRS RX ile APRS TX aynı app'te olsun, menü arasında gezmek gerekmesin. Yalnızca inceleme ve plan yapıldı, kod yazılmadı. Plan: [APRS_LINK_PLAN.md](APRS_LINK_PLAN.md).
- Docker imajı hazır. `rssimeter` derlendi: 532 B (header'da `code_size`; `.bin` 596 B). Cihazda denenmedi.
- APRS app'leri ölçüldü: RX 3592 B (+3832 B asset, neredeyse dolu), TX 3296, Edit 3360, DIGI 3192, KISS TNC 3620. Tek app'te birleştirmeye yer yok. DIGI ve KISS RX+TX yapıyor ama zengin ekran olmadan.
- Loader (`app_overlay.c:1524`) handoff zincirini döngüyle çalıştırıyor; iki app arasında yalnızca tuşların bırakılmasını bekliyor. Ekran tamponuna dokunmuyor (bu bir RAM kanalı olarak kullanılabilir, ama geçmiş korunmayacağı için gerek kalmadı).
- APRS Edit profili, config proxy ile **`APRS TX` adını** hedefleyerek yazıyor (`aprsedit/gen_assets.py: TARGET`). Bu yüzden kopya yaklaşımında üç app'in de kopyalanması gerekiyor.
- Soru-cevapla alınan kararlar: handoff köprüsü; yalnızca elle gönderim + akıllı kanal erişimi (periyodik beacon yok); geçmiş korunmaz; upstream app'lere dokunulmaz, kopya app'ler yazılır: **APRS Link / APRS Link TX / APRS Link Ed** (menü 13 karakter gösteriyor); APRS Link merkezde; RX'ten hiçbir özellik çıkarılmaz.

**Doğrulanmadı**
- RX'e eklenecek kodun 504 B boş alana sığıp sığmadığı.
- `REG_0C` bit 1'in squelch durumu olduğu (DIGI'den alındı).
- Gönderim sırasında RX'in kör kalacağı süre (~1.3–1.5 s tahmini).

## 2026-12-07 — Fork, doküman düzeni

Kullanıcı: "ana repoyu private forklayıp yaptıklarımızı oraya pushlayalım".
- GitHub public bir repo'nun private fork'una izin vermiyor → kullanıcı **public fork**'u seçti (`RedLighterr/uv-k1-k5v3-firmware-custom`). Remote'lar: `origin` = fork, `upstream` = armel.
- Dokümanlar repo dışından (`TELSIZ/CLAUDE.md`, `TELSIZ/docs/`) repo içine taşındı: `CLAUDE.md` kökte, diğerleri `notes/` altında. `docs/` adı kullanılmadı çünkü upstream `.gitignore` `/docs`'u dışlıyor.
- Doküman yapısı kullanıcının başka bir projesinden (SDK-Infrastructure-Dashboard) esinlendi: task başında PROGRESS/TODO okuma kuralı, "ÇOK ÖNEMLİ" bölümleri, commit kuralı (yalnızca istenince; mesajda Claude/AI ibaresi yok), `notes/WORKFLOW.md`.
- `v6.3.0-work` dalı commit'lenip fork'a push'landı. `upstream` remote'unun push adresi `DISABLED` (yanlışlıkla push'a karşı).
- Fork'un GitHub varsayılan dalı `v6.3.0-work` yapıldı (`gh repo edit --default-branch`).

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
