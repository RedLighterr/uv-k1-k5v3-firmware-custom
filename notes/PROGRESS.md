# PROGRESS.md

Proje ilerleme günlüğü. En yeni kayıt en üstte. Her task tamamlandığında buraya bir kayıt eklenir: ne yapıldı, hangi kararla, neyin **doğrulanmadığı**.

## 2026-12-07 — APRS Link Faz 1: Link TX gönder-ve-dön

Faz 0 kullanıcı tarafından cihazda doğrulandı, commit'lenip push'landı (`4eadb7b0`). Faz 1 commit'lenmedi.
- `aprslink_profile.h`: handoff protokol sabitleri eklendi (`LINK_CMD_SEND`, `LINK_RET_SENT/DENIED/NOCALL`, `LINK_RET_LEN`).
- `aprslinktx_app.c`:
  - Açılışta `handoff_read` okunuyor. `LINK_CMD_SEND` gelirse paket gönderiliyor, `{status, tx_state kodu}` APRS Link'e döndürülüyor ve app çıkıyor. Bu modda `cfg_save` yok.
  - Ayar modunda EXIT, `handoff("APRS Link", NULL, 0)` ile Link'e döndürüyor. Link yüklü değilse menüye çıkılıyor.
  - Ayar modunda PTT/MENU ile test gönderimi kaldı; kanal beklenmiyor.
  - Beacon zamanlayıcısı tamamen kaldırıldı: `IV_MIN`, `iv`, `due`, `arm()`, 3 tuşu, geri sayım kapsülü ve `sub()`. Config 4 bayt oldu (magic `0xAA`, seviye, twist, görünüm). A8/A9 formatlarından dönüştürme kodu da kaldırıldı; bu kopyanın öyle bir config'i hiç olmadı.
  - Sonuç kodu, TX'in `ST_*` durumunun kendisi; uyum `_Static_assert` ile korunuyor.
- Derleme: Link TX **3300 → 3104 B** (−196). Uyarı yok. Link Ed değişmedi (3368 B).
- Plan dosyasındaki protokol tablosu gerçek uygulamaya göre güncellendi. Ayrı bir `LINK_CMD_SETTINGS` gerekmedi: mesajsız açılış zaten ayar modu.

**Cihaz testi (kullanıcı, 2026-12-07):** "her şey çalışıyor". Doğrulananlar: menü → Link TX → EXIT → APRS Link; 0 → Link Ed → EXIT → Link TX; PTT test gönderimi; 3 tuşunun etkisiz olması.

**Doğrulanmadı**
- Gönder modu: Faz 2'de APRS Link komutu gönderince test edilecek.

## 2026-12-07 — APRS Link Faz 0: kopyalar ve yeniden adlandırma

Plan commit'lenip push'landı (`16915cde`), ardından Faz 0 yapıldı. Bu iş commit'lenmedi.
- Upstream v6.3.0'dan kopyalanan app'ler (`git show HEAD:` ile, `test/` ve README'ler hariç):
  - `aprsrx` → `App/apps/aprslink/` (APRS Link)
  - `aprstx` → `App/apps/aprslinktx/` (APRS Link TX)
  - `aprsedit` → `App/apps/aprslinked/` (APRS Link Ed)
  - `aprs_profile.h` → `aprslink_profile.h`
- Değişiklikler yalnızca adlar ve referanslar. Mantığa dokunulmadı:
  - `APP_NAME`, sürüm 0.1, include'lar, `cdefine` header adı
  - Ed'in proxy `TARGET = b"APRS Link TX"`
  - Handoff adları `APRS Link TX` / `APRS Link Ed`, ayrıca ileride kullanılacak `APRS_LINK_APP_NAME = "APRS Link"`
  - TX'teki `No APRS Edit` metni `No Link Ed` oldu
  - Her `.c` dosyasının başına kaynak notu eklendi
- Ekran başlıkları orijinallerle aynı genişlikte tutuldu: `LINK RX`, `LINK TX`, `LINK EDIT`. Durum çubuğundaki kapsül ve ikon x konumları sabit olduğu için başlık uzarsa çakışma olurdu.
- Derleme sonuçları (orijinale göre): Link 3592 B (aynı), Link TX 3300 B (+4: daha uzun handoff adı; asset −4), Link Ed 3368 B (+8: daha uzun proxy hedef adı). `.app` başlıkları Docker içindeki Python ile okundu: adlar, API ≥ 3 ve caps (TX/Ed `0x20` = config proxy) doğru.
- `git diff --no-index` ile orijinallere karşı farkın yalnızca yukarıdakilerden ibaret olduğu doğrulandı.
- Ortam: yerelde Python yok (Store kısayolu); CLAUDE.md'ye Docker içinde çalıştırma komutu eklendi.
- Config magic değiştirilmedi (planda öyle yazıyordu): app config'i slot başına ve sahip adıyla tutuluyor (`APP_CFG_OWNER`), bu yüzden orijinal TX ile karışmaz.

**Cihaz testi (kullanıcı, 2026-12-07):** "testler doğru". Üç app orijinallerle yan yana kuruldu; Link TX → 0 → Link Ed → EXIT → Link TX zinciri ve profil kaydı çalışıyor, APRS Link dinliyor.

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
