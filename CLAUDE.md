# CLAUDE.md

> **Her task başında önce [notes/PROGRESS.md](notes/PROGRESS.md) (son kayıt) ve [notes/TODO.md](notes/TODO.md) dosyalarına bak.** Task bittiğinde ikisini güncelle: tamamlanan işi PROGRESS.md'ye tarihli kayıt olarak ekle, TODO.md'de işaretle/kaldır.

Kullanıcıyla **Türkçe** konuş. Kod, kod yorumları ve commit mesajları **İngilizce** (upstream stiline uyum).

## Proje Nedir

Quansheng **UV-K1 mini** el telsizi için **overlay app** geliştirme. Cihazda **armel/uv-k1-k5v3-firmware-custom — Labs v6.3.0** kurulu; bu repo o firmware'in fork'u. Overlay app'ler yalnızca Labs sürümünde var.

Overlay app = harici SPI flash'ta duran, çalışırken 4 KiB RAM overlay'e kopyalanan bağımsız kod blob'u (`.app`). Firmware'i yeniden flash'lamadan app eklenip çıkarılabilir. İlk hedef: **radyo araçları**.

Teknik referans → [notes/OVERLAY_NOTLARI.md](notes/OVERLAY_NOTLARI.md). Asıl kaynak: `App/apps/app_api.h`.

## Repo ve dal düzeni — ÇOK ÖNEMLİ

| Remote | Adres | Rol |
|---|---|---|
| `origin` | `RedLighterr/uv-k1-k5v3-firmware-custom` (**public** fork) | bizim çalışmamız |
| `upstream` | `armel/uv-k1-k5v3-firmware-custom` | firmware'in asıl reposu, yalnızca çekilir |

- **Çalışma dalı: `v6.3.0-work`** (`v6.3.0` tag'inden). Kendi işimiz yalnızca bu dalda.
- **`main` upstream'in aynasıdır** (şu an v7.x); oraya commit atılmaz, oradan app derlenmez.
- **App'ler cihazdaki firmware ile aynı sürümden derlenir** (ABI/API seviyesi uyumu). Kullanıcı firmware'i yükseltirse: yeni tag'den yeni dal (`vX.Y.Z-work`) açılır, bizim commit'ler oraya taşınır (cherry-pick/rebase), app'ler yeniden derlenip test edilir. Önce kullanıcıya sor.
- **Fork public:** commit'lenen her şey herkese açık. Kalibrasyon/EEPROM dump'ı, kişisel bilgi, sır **commit'lenmez**.

## Bizim dosyalarımız (upstream'e ek)

```
CLAUDE.md                 bu dosya
notes/                    proje dokümanları (upstream /docs'u gitignore'luyor, o yüzden notes/)
  TODO.md                 yapılacaklar
  PROGRESS.md             ilerleme günlüğü + kararlar
  OVERLAY_NOTLARI.md      overlay ABI/API/bellek/derleme/yükleme notları
  WORKFLOW.md             derleme, yükleme, test akışı
App/apps/<bizim-app>/     kendi app'lerimiz (liste: notes/TODO.md "Bizim app'ler")
App/apps/aprslink_profile.h  APRS Link ailesinin ortak başlığı (aprs_profile.h kopyası)
App/apps/lib/             oyunlar için ortak kaynak kütüphanesi (music.h …); kurallar lib/README.md
```

> **App'ler arası:** RAM'de aynı anda tek app var; bir app başka bir app'in fonksiyonunu çağıramaz. Ortak kod kaynak olarak paylaşılır (`App/apps/lib/`, header-only). Büyük ekranlar (dükkan, envanter) gerekirse ayrı app olur ve `handoff` ile geçilir; yalnızca 32 B mesaj + 16 B config taşınır (karar 2026-12-07).

> **Klasör kuralı:** CLAUDE.md kökte kalır. Diğer tüm bizim `.md` dosyalarımız `notes/` altında. Upstream dosyalarına (README.md, firmware kaynakları, mevcut app'ler) gerekmedikçe dokunulmaz; dokunmak gerekirse önce kullanıcıya sor.

## Komutlar (kullanıcı sözlü isteği → aksiyon)

Kullanıcı **"derle" / "build al"** dediğinde (repo kökünden, Git Bash):
```bash
./compile-app.sh <app-klasoru>      # ör. ./compile-app.sh rssimeter
```
Docker Desktop açık olmalı (`docker info` hata verirse önce başlat). Çıktı `build/Apps/<AppName>.app`; tablodaki 4096 B bütçeyi kontrol et.

Detaylar (yükleme, test) → [notes/WORKFLOW.md](notes/WORKFLOW.md).

## Overlay app kuralları — ÇOK ÖNEMLİ

- Kod + rodata + data + bss **≤ 4096 B** (VMA `0x20000280`). Büyük sabit veri → asset (≤ 3840 B, `api->asset_read`).
- `-nostdlib`: libc yok. Derleyicinin ürettiği `memset`/`memcpy` için app içinde tanım.
- Firmware sembolüne doğrudan erişim **yok**; her servis `const app_api_t *api` üzerinden. v6.3.0 = **API level 3** → `APP_API_MIN=3`.
- Cortex-M0+'ta donanım bölme yok: sabite bölmeyi çarpma+shift ile yap ya da `api->idivmod`.
- App çalışırken harici flash'a yazılmaz; `cfg_save` vb. yalnızca stage eder, çıkışta commit edilir.
- Giriş: `__attribute__((section(".text.entry"), used)) void app_main(const app_api_t *api)`.
- Döngüde `backlight_update()` ve periyodik `battery_sample()` çağır; EXIT ile çıkılabilsin.
- **Radyo çipi BK4829** (UV-K1 / K5 v3). Register değerleri için **`App/driver/bk4829.c`**'ye bak, `bk4819.c`'ye (eski K5) **değil**: iki dosyada aynı fonksiyon adları var ama değerler farklı olabiliyor (ör. RX_TurnOn'da REG_37: 4829'da `0x9F1F`, 4819'da `0x1F0F`; yanlışı alıcıyı sağır etti, bkz. CSS Finder v0.1). Mümkünse sabit yazma: mevcut değeri `bk_read` ile oku, sakla, geri yaz (firmware'in `spectrum.c` kalıbı).
- App korumasız native koddur: hatalı app radyoyu kilitleyebilir. Riskli register/flash işlerinde kullanıcıyı uyar.
- **TX yapan kod:** yazmadan önce kullanıcıya söyle; frekans/güç/mod lisans ve mevzuata uygun olmalı (sorumluluk kullanıcıda).

## Yeni app ekleme

1. `App/apps/<klasor>/` → `<klasor>_app.c`, `app.ld`, `build.sh`. Şablon: `App/apps/rssimeter/`.
2. `build.sh`: `APP_NAME` (≤ 16 karakter; `.app` adı bundan, boşluksuz), `APP_VER`, `APP_API_MIN=3`.
3. `notes/TODO.md` "Bizim app'ler" tablosuna ekle.

## Commit Kuralı — ÇOK ÖNEMLİ

1. **Kullanıcı açıkça söylemedikçe commit atılmaz.** Bir işin bitmiş olması ya da daha önce commit istenmiş olması sonraki işler için izin sayılmaz. Stage, push ve dal değiştirme için de aynısı: yalnızca istenirse.
2. **Commit mesajına (ve PR açıklamasına) Claude/yapay zeka notu, `Co-Authored-By: Claude …` satırı ya da "Generated with Claude Code" gibi bir ibare eklenmez.** Mesaj yalnızca değişikliği anlatır. Bu kural araçların varsayılan attribution davranışının önüne geçer.
3. Push yalnızca `origin`'e (fork). `upstream`'e asla push/PR yok (kullanıcı ayrıca istemedikçe).

## Ortam

- Windows 11, Git Bash + PowerShell. GitHub CLI (`gh`) bağlı.
- Yerel ARM toolchain yok — derleme yalnızca Docker içinde (`uvk1-uvk5v3` imajı, repo kökündeki `Dockerfile`).
- **Yerelde Python yok** (`python` yalnızca Microsoft Store kısayolu). Python gerekiyorsa Docker içinde çalıştır:
  `MSYS_NO_PATHCONV=1 docker run --rm -v "$PWD":/w -w /w uvk1-uvk5v3 python3 -I <script>`

## Diğer Dokümanlar

- [notes/PROGRESS.md](notes/PROGRESS.md) — ilerleme günlüğü (ne yapıldı, ne zaman, hangi kararla)
- [notes/TODO.md](notes/TODO.md) — yapılacaklar, fikir havuzu, bizim app listesi
- [notes/OVERLAY_NOTLARI.md](notes/OVERLAY_NOTLARI.md) — overlay app teknik referansı
- [notes/WORKFLOW.md](notes/WORKFLOW.md) — derleme / yükleme / test akışı
- [notes/APRS_LINK_PLAN.md](notes/APRS_LINK_PLAN.md) — APRS RX+TX handoff köprüsü (APRS Link) planı ve kararları
- [notes/RANGE_TEST_PLAN.md](notes/RANGE_TEST_PLAN.md) — Range Test (ping-pong bağlantı testi + mesafe deneyi) planı
- [README.md](README.md) — upstream firmware'in kendi README'si (özellikler, sürüm notları)
