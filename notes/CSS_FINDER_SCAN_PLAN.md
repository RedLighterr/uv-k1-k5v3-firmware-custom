# CSS Finder — tarama modu ve okunur tuş paneli (plan)

Durum (2026-12-07):
- **Faz 1 (okunur panel) CSS Finder'da yapıldı** ve cihazda doğrulandı.
- **Faz 2 + 3 ayrı bir app olarak yazıldı: CSS Scan** (`App/apps/cssscan`). Kod: 4084 B (12 B boş). Cihazda henüz denenmedi.

### Karar değişikliği: tarama ayrı app (2026-12-07)

Faz 2 (menü + aralık girişi) CSS Finder'a eklenince kod 4244 B oldu ve 4 KiB sınırını aştı; tarama motoru ~450 B daha istiyordu. Kullanıcıya dört seçenek sunuldu: ayarlar ayrı app, aralık girişini sadeleştirmek, tarama ayrı app, önce sıkıştırma. Kullanıcı **"tarama ayrı app olsun"** dedi:
- **CSS Finder** Faz 1 haliyle kaldı (3084 B). Faz 2 değişiklikleri geri alındı.
- **CSS Scan** = CSS Finder + mini menü + aralık girişi + tarama motoru. Sığması için:
  - Özellik kaybettirmeyen adımlar: ton tabloları asset'ten yığına; liste ve kilitler yığına; API pointer'ı yerel değişkende; Start/End sıralı tutuluyor; tekrarlayan bir metin kısaltıldı.
  - Kullanıcının onayladığı kesintiler: tuş panelinde 1 px boşluk yok (çerçeve var, sayfada 7 tuş); menüde Skip/Lock satırları yok (`3`/`9` tuşları var); DCS ters adı satırı yok; frekans girişi noktasız gösteriliyor (`1455`).
- Aşağıdaki tasarım CSS Scan için geçerli; yukarıdaki kesintiler hariç.

## İstek

1. İki frekans arasında, app'te seçilen adımlarla tarama. Sinyal gelen frekansta durup tonu çözmek.
2. `F` ile açılan tuş haritası paneli okunaklı olsun (şu an 3x5 font, okunması zor).

## Kararlar (soru-cevap, 2026-12-07)

| Konu | Karar |
|---|---|
| Aralık | **Tuşlarla girilir** (başlangıç/bitiş). İlk açılışta VFO ± 1 MHz önerilir; kaydedilir. |
| Frekans girişi | **kHz rakamları**, ana ekrandaki gibi: `1 4 5 5 0 0` = 145.500 MHz. `*` son rakamı siler. 1 GHz üstü 7 rakam. |
| Adımlar | **5 / 6.25 / 10 / 12.5 / 25 kHz**, varsayılan 12.5 kHz. |
| Sinyalde | **Dur, bitince devam:** sinyal sürdükçe kal ve tonu çöz; sinyal kesildikten ~2 s sonra devam et. Bulunan kanal ve ton listeye eklenir. |
| Takılma (birdie / sürekli yayın) | **Atla + oturum boyunca kilitle** (en fazla 8 frekans, app kapanınca sıfırlanır). |
| Tuş yapısı | **`0` mini menü açar.** Ek olarak tarama açıkken hızlı tuşlar: **`3` atla, `9` kilitle**. |
| VFO'ya yazma (MENU / `*`) | Taramada bulunan kayıt için **frekans + ton**. Ofset, güç ve diğer ayarlar korunur. |
| Tuş paneli | **Büyük (normal 7 px) font, sayfalı.** Tuş adı ters (beyaz zemin) kapsülde. Sayfa değiştirme UP/DOWN ya da F, kapatma EXIT. |
| Dil | **İngilizce** (fontta Türkçe karakter yok; README ile tutarlı). |

## Mini menü (`0`)

```
█ MENU █
> Scan          OFF        MENU: aç/kapa
  Range   145.000-146.000  MENU: aralık ekranı
  Step          12.5k      MENU: sıradaki adım
  Skip freq                (yalnızca tarama açıkken)
  Lock freq                (yalnızca tarama açıkken)
  Clear locks     (2)
```

UP/DOWN satır seçer, MENU uygular, EXIT kapatır.

Aralık ekranı:

```
RANGE
>Start  145.500     rakam yaz (kHz), * sil
 End    146.000
UP/DN: alan   MENU: kaydet   EXIT: iptal
```

## Teknik tasarım

- **Frekans değiştirme** (Spectrum3D'nin `tune()` fonksiyonu gibi): REG_38 = f & 0xFFFF, REG_39 = f >> 16 (f 10 Hz biriminde), ardından REG_30 = 0 → kaydedilmiş REG_30. REG_51 (CSS tarama modu) korunur. Çip sabiti yazılmaz (BK4829 dersi).
- **RF yolu kısıtı:** Loader VFO'ya göre VHF/UHF filtre yolunu (280 MHz sınırı) seçiyor. Aralık **VFO ile aynı tarafta** olmalı ve 630–840 MHz boşluğuna girmemeli. Aksi halde aralık kaydedilmez ve "Range: other band" uyarısı gösterilir.
- **Adım başına bekleme:** frekans değiştirilir → ~30–40 ms PLL/RSSI oturması → squelch biti (REG_0C bit 1) okunur. 1 MHz / 12.5 kHz = 80 kanal, yani bir tur ≈ 3 s. Bekleme süresi bir sabit; cihazda ayarlanacak.
- **Sinyalde:** taramayı durdur, mevcut CSS okuma döngüsü (200 ms) çalışsın. Squelch 2 s kapalı kalınca sonraki adımdan devam et.
- **Kilit listesi:** RAM'de 8 frekans; taramada atlanır.
- **Liste:** kayda frekans eklenir (`uint32`). Taramada satır `> 145.5125 88.5 x3` gibi; tek frekans modunda frekans gösterilmeyebilir (uygulamada karar verilecek).
- **VFO'ya yazma:** `beam_get` → `rx_frequency = kaydın frekansı` + ton alanları → `vfo_stage`. Ofset yönü ve miktarı VFO'dan korunur.
- **Ekran (tarama):** satır 0–1'de canlı ton varsa ton, yoksa taranan frekans büyük rakamlarla (`draw_frequency`). Satır 2'de durum (`SCAN 145.000-146.000 12.5k` / `CTCSS meas 88.4`).
- **Config (16 B sınırı):** magic, hoparlör, adım indeksi, başlangıç (4 B), bitiş (4 B) = 11 B.
- **Panel:** normal fontla `print_normal`, tuş kapsülü için o satırdaki ilgili fb sütunları XOR'lanıyor (normal font için ters yazma API'si yok). Sayfa göstergesi `1/2`.

## Boyut bütçesi

Şu an 2816 B (1280 B boş). Tahmini ekler: tarama ~400 B, mini menü ~300 B, aralık ekranı ~350 B, listede frekans ~150 B, sayfalı panel ~150 B. Toplam **~1.35 KB**, yani sınırda. Önlem: panel metinleri, menü etiketleri ve mesajlar **asset alanına** taşınır (3840 B boş). Bu, rodata'dan ~300 B açar; metinler `asset_read` ile yığına okunur (APRS app'lerindeki kalıp).

## Fazlar

| Faz | İş | Bitti sayılma şartı |
|---|---|---|
| 1 | Asset altyapısı (`gen_assets.py`) + sayfalı büyük fontlu panel | Panel cihazda okunaklı |
| 2 | Mini menü + aralık ekranı + config | Aralık girilip kaydediliyor, adım dönüyor |
| 3 | Tarama motoru: frekans değiştirme, bekleme, dur/devam, atla/kilitle, listede frekans, VFO'ya frekans + ton | Bilinen bir kanalı bulup tonunu çözüyor |
| 4 | Cihazda bekleme süresi ayarı, README, PROGRESS | — |

## Riskler / açık noktalar

- Squelch bitinin frekans değişiminden sonra ne kadar sürede güvenilir olduğu bilinmiyor. Çok kısa beklemede sinyal kaçar, çok uzunda tarama yavaşlar. Cihazda ölçülecek. Gerekirse firmware'in hızlı tarayıcısı gibi glitch göstergesi (REG_63) ile beklenir.
- Squelch eşikleri VFO frekansına göre (bant kalibrasyonu) ayarlı. Aynı bant içinde sorun yok, ama aralık bant kenarına yakınsa hassasiyet değişebilir.
- Geniş aralık + küçük adım = yavaş tur (ör. 10 MHz / 5 kHz = 2000 adım ≈ 70 s). Ekranda tur süresi gösterilebilir ya da uyarı verilebilir.
- 4096 B sınırı: asset taşıması yapılmazsa sığmayabilir.
