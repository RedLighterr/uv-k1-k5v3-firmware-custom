# WORKFLOW.md

## Task akışı

Her task başında [../CLAUDE.md](../CLAUDE.md) kuralına göre önce [PROGRESS.md](PROGRESS.md) (son kayıt) ve [TODO.md](TODO.md) okunur. Task bitince:

- Yapılan iş `PROGRESS.md`'ye tarih + kısa açıklama + **Doğrulanmadı** maddeleriyle eklenir.
- İlgili madde `TODO.md`'de işaretlenir / güncellenir; yeni app ise "Bizim app'ler" tablosuna eklenir.
- Yeni öğrenilen teknik bilgi (API davranışı, tuş kodu, register vb.) [OVERLAY_NOTLARI.md](OVERLAY_NOTLARI.md)'ye işlenir.

## Derleme ("derle" / "build al")

Repo kökünden, Git Bash:

```bash
docker info >/dev/null || echo "Docker Desktop'ı başlat"
./compile-app.sh <app-klasoru>          # tek app
./compile-app.sh rssimeter beacon       # birkaç app
```

- Docker imajı `uvk1-uvk5v3` yoksa `compile-app.sh` önce onu build eder (ilk sefer uzun: ARM toolchain).
- Her app kendi klasöründe `build.sh` ile derlenir: compile → objcopy → `pack_app.py` → `<AppName>.app`.
- Çıktı: `build/Apps/<AppName>.app` (gitignore'da). Ara dosyalar (`.elf/.bin/.map/.app`) app klasöründe, onlar da gitignore'da.
- Tablo: `Code (B)` ≤ 4096 olmalı; aşarsa `OVERFLOW` ve build başarısız.

## Radyoya yükleme

**(doğrulanmadı)** Aday: [UV Studio](https://armel.github.io/uvstudio/) — tarayıcıdan Web Serial (Chrome/Edge), USB-C kablo. Firmware tarafı slot komutları `App/app/uart.c` içinde (`0x0730` info, `0x0732` erase, `0x0734` write, `0x0736` validate). Doğrulanınca adımları buraya yaz.

## Cihazda test

- App'i radyoda Apps menüsünden başlat.
- Kontrol listesi: ekran düzgün mü, tuşlar doğru mu (K1 mini tuş yerleşimi), EXIT ile çıkılıyor mu, çıkınca radyo normal mi, pil/arka ışık çalışıyor mu.
- Sorun olursa: radyoyu kapat-aç; app yalnızca çalışırken RAM'de, firmware etkilenmez (flash'a yazan kod hariç).

## GitHub Release (fork'ta)

Kullanıcı istemeden yapılmaz. Örnek: `aprslink-v0.1`.

- **Tag adı app ailesine özel olmalı** (`<aile>-vX.Y`): fork, upstream'in `v6.3.0` gibi firmware tag'lerini de taşıyor.
- Çalışma alanı temiz olmalı ve `.app` dosyaları **yayınlanacak commit'ten temiz derlenmeli** (`rm build/Apps/<...>.app` sonra `./compile-app.sh ...`).
- **GitHub `.app` ekini kabul etmiyor** → `.app` dosyalarını zip'le (PowerShell `Compress-Archive`), zip'i ekle.
- `--target` için **tam SHA** ver (`git rev-parse HEAD`); kısa SHA 422 hatası veriyor.
- Bilinen sorun varsa ya da sürüm < 1.0 ise `--prerelease` kullan.

```bash
gh release create <tag> <zip> -R RedLighterr/uv-k1-k5v3-firmware-custom \
  --target "$(git rev-parse HEAD)" --title "<başlık>" --notes-file <not.md> --prerelease
```

## Upstream'den güncelleme (firmware yükseltilince)

Kullanıcıya sormadan yapılmaz.

```bash
git fetch upstream --tags
git checkout -b vX.Y.Z-work vX.Y.Z
git cherry-pick <bizim commit'ler>      # ya da: git rebase --onto vX.Y.Z v6.3.0 v6.3.0-work
./compile-app.sh <bizim app'ler>
```

`app_api.h`'deki `APP_API_LEVEL` ve tablo değişikliklerini kontrol et; app'leri cihazda yeniden test et.
