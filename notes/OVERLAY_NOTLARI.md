# Overlay app notları (firmware Labs v6.3.0)

Kaynaklar: `App/apps/app_api.h` (ABI), `App/apps/app_overlay.h/.c` (loader),
`App/apps/pack_app.py` (paketleyici), `compile-app.sh` (derleme), `App/app/uart.c` (yükleme komutları).

Doğrulanmamış bilgiler **(doğrulanmadı)** ile işaretli.

## Mimari

- App = harici SPI flash'ta (PY25Q16) duran bağımsız kod blob'u. Başlatılınca header + CRC kontrol edilir,
  kod **4 KiB RAM overlay**'e kopyalanır (VMA `0x20000280`, flash sektör önbelleği ile paylaşımlı) ve çalıştırılır.
- Tek seferde tek app çalışır (modal). Çıkınca menüye (veya `APP_FLAG_EXIT_TO_MAIN` ile ana ekrana) döner.
- Sandbox **yok**: app ayrıcalıklı native kod. Hatalı app → watchdog reset ya da daha kötüsü.

## Flash yerleşimi

- Apps bölgesi `0x102000`'den başlar, **48 slot × 8 KiB**.
- Slot içi: `0x000` header (64 B) · `0x040` config (16 B, `cfg_save`) · `0x050` config sahibi adı ·
  `0x100` asset'ler (≤ 3840 B) · `0x1000` kod (≤ 4 KiB).

## Bellek ve derleme kısıtları

- Kod + rodata + data + bss ≤ **4096 B**. `.bss` loader tarafından sıfırlanır.
- Büyük diziler stack'e konabilir (foxhunt geçmiş tamponunu `app_main` stack'inde tutuyor).
- `-nostdlib -ffreestanding -fno-builtin`; libc yok. Derleyicinin ürettiği `memset`/`memcpy` çağrıları için app içinde tanım.
- Bölme: donanım yok. Sabite bölmeyi çarpma+shift ile yap ya da `api->idivmod/uidivmod`.
- Sayı yazdırma: `api->append_i32 / append_u32` (NUL koymaz, sonu döndürür).
- Thumb-1 ipucu: tüm global state'i tek `struct g` içinde tut (kod küçülür).

## API (level 3) — sık kullanılanlar

- Ekran: `fb` (128×(7×8) framebuffer), `display_clear`, `status_clear`, `status_line`, `draw_line`, `draw_rect`,
  `print_normal/bold` (satır bazlı), `print_tiny` (**piksel** x,y; 3×5 font), `print_inverse` (satır),
  `display_freq`, `draw_frequency(f_10hz, x≤33, line)`, `draw_battery`, `blit_status`, `blit_full`, `blit_page`.
- Girdi: `get_key()` → `APP_KEY_*` (`APP_KEY_INVALID` = tuş yok). `nav_dir(key)`: UP/DOWN'ı yöne çevirir
  (UV-K1'de LEFT/RIGHT → -1/+1).
- Zaman: `delay_ms`, `ticks_ms` (10 ms çözünürlük), `cycles_48mhz`. Döngüde `backlight_update()` ve
  periyodik `battery_sample()` çağır.
- Radyo: `rssi_dbm`, `rx_freq`/`tx_freq` (10 Hz birimi), `bk_read/bk_write` (BK4819 register), `set_agc`,
  `set_af`, `audio_path`, ton fonksiyonları.
- RX ses örnekleme: `af_capture_open/sample/close` (PA4, 12-bit).
- TX: `tx_state` (0 = izin var), `tx_set_params`/`tx_prepare`, `tx_tone`, `tx_carrier`, `tx_end`.
- Kalıcılık: `cfg_load/cfg_save` (≤ 16 B, çıkışta commit). `vfo_stage` (çıkışta VFO ayarla).
- Diğer: `rand32`, `asset_read`, `handoff/handoff_read` (app'ten app'e geçiş), `serial_read/write/ctl` (USB-C CDC, `APP_CAP_SERIAL`).

## Radyo çipi: BK4829

- UV-K1 / K5 v3'te çip **BK4829**. Firmware `App/driver/bk4829.c` ile derleniyor (`App/CMakeLists.txt`). `App/driver/bk4819.c` eski K5'in sürücüsü; fonksiyon adları aynı ama register değerleri farklı olabiliyor.
- Doğrulanmış fark: `BK4819_RX_TurnOn` REG_37'ye 4829'da **`0x9F1F`** (band gap, XTAL, DSP, LDO bypass), 4819'da `0x1F0F` yazıyor. CSS Finder v0.1 `0x1F0F` yazınca alıcı sağır kaldı: RSSI ≈ −170 dBm, yani RSSI register'ı 0 ve −160 + band düzeltmesi.
- Güvenli kalıp: register'a sabit yazmak yerine loader'ın bıraktığı değeri oku, sakla, geri yaz (`spectrum.c:452-454`: `reg = read(30); write(30, 0); write(30, reg)`). Loader app'i başlatmadan önce `RADIO_SetupRegisters(true)` çağırıyor, yani alıcı açık ve doğru ayarlı oluyor.
- CxCSS tarama (REG_51 = 0x0300, sonuç REG_68/69/6A) iki çipte aynı.

## Paketleme (`pack_app.py`)

Önemli seçenekler: `--name` (≤ 16), `--ver`, `--api-min`, `--vma`, `--assets <bin>` (api-min ≥ 2),
`--screensaver`, `--exit-main`, `--save-screen`, `--shortcut <id>`, `--require <cap>` (fm, sysinfo, serial, ...).

## Yükleme

- Firmware tarafı UART komutları: `0x0730` slot info · `0x0732` erase · `0x0734` write · `0x0736` validate.
- Araç: muhtemelen **UV Studio** (web, Web Serial) **(doğrulanmadı)**.

## Referans app'ler

| App | Neden bakılır |
|---|---|
| `rssimeter` | Bizim sade iskeletimiz (asset yok). |
| `foxhunt` | RSSI, attenuator (REG 0x13), ses/blip, config kaydı, geçmiş grafiği. |
| `sysinfo` | Sistem bilgisi slotları (`--require sysinfo`). |
| `sigfind`, `spectrum3d` | Tarama/spektrum fikirleri. |
| `snake`, `sokoban` | Asset kullanımı, oyun döngüsü. |
