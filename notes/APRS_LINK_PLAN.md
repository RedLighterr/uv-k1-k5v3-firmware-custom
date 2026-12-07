# APRS Link — APRS RX + TX tek akışta (plan)

Durum: **plan** (2026-12-07). Kod yazılmadı.

## Sorun

APRS alımı (APRS RX) ve gönderimi (APRS TX) iki ayrı overlay app. Beacon göndermek için RX'ten çıkıp menüden TX'i açmak, sonra tekrar RX'e dönmek gerekiyor.

## Neden tek app'te birleştirilmiyor

Derleme ölçümü (v6.3.0, `./compile-app.sh`):

| App | Kod (B) | Boş (B) | Asset (B) |
|---|---|---|---|
| APRS RX | 3592 | 504 | 3832 / 3840 |
| APRS TX | 3296 | 800 | 3229 |
| APRS Edit | 3360 | 736 | 3702 |
| APRS DIGI (RX+TX, sade ekran) | 3192 | 904 | 236 |
| KISS TNC (RX+TX+USB, sade ekran) | 3620 | 476 | 339 |

- RX ile TX'in toplam kodu ~6.9 KB; overlay 4096 B.
- DIGI ve KISS TNC alma ile göndermeyi tek app'te yapıyor ama RX'in zengin ekranını (Mic-E çözme, 48 sembol bitmap'i, kaydırma, 5 paketlik geçmiş) taşımıyor.
- Kararımız: zengin RX ekranı kalsın, **iki app handoff ile birbirine bağlansın**. Kullanıcı menüye hiç dönmez.

## Kararlar (soru-cevap, 2026-12-07)

| Konu | Karar |
|---|---|
| Yaklaşım | **Handoff köprüsü**: RX ve TX ayrı app'ler olarak kalır, otomatik geçiş yapar. |
| Gönderimi tetikleme | **Yalnızca elle** (PTT/MENU) + **akıllı kanal erişimi**: kanalın boşalması beklenir, rastgele gecikme eklenir. Periyodik otomatik beacon **yok**. |
| RX geçmişi | Korunmaz. Her gönderimden sonra RX boş başlar. |
| Upstream app'ler | **Dokunulmaz.** Kopyalanır ve yeni adlar verilir. Orijinal APRS RX/TX/Edit yüklü kalabilir. |
| TX'in rolü | **APRS Link merkezdir.** TX arka planda gönderip geri döner. TX'in ayar ekranına bir tuşla gidilir, EXIT ile Link'e dönülür. |
| Kod bütçesi | RX'ten **hiçbir özellik çıkarılmaz.** Sığmazsa önce kod optimizasyonu yapılır, yine sığmazsa kullanıcıya sorulur. |
| İsimler | **APRS Link** / **APRS Link TX** / **APRS Link Ed** (menü en fazla 13 karakter gösteriyor). |
| Kanal hiç boşalmazsa | **Süresiz bekle** (`WAIT`); EXIT iptal eder. |
| Link TX beacon zamanlayıcısı | **Kaldırılır.** |
| Link TX ayar ekranında PTT/MENU | **Kalır**, kanal beklenmeden doğrudan gönderir (ayar denemesi için). |

## Mimari

```
                  ┌──────── PTT / MENU ────────┐
                  │  (kanal boşalana kadar     │
                  │   bekle + rastgele gecikme)▼
          ┌─[ APRS Link ]◄── SENT/DENIED ──[ APRS Link TX ]  (paketi gönder, ~1 s)
          │   alım ekranı                     gönder modu
          │
          │ 0 tuşu                  EXIT ──► APRS Link
          ▼
    [ APRS Link TX ] ──── 0 ────► [ APRS Link Ed ]
      ayar modu                     profil editörü
      (seviye, twist, görünüm)      EXIT ──► APRS Link TX (ayar modu)
```

| Klasör | Kaynak | `APP_NAME` | Dosya |
|---|---|---|---|
| `App/apps/aprslink/` | `aprsrx/` kopyası | `APRS Link` | `APRSLink.app` |
| `App/apps/aprslinktx/` | `aprstx/` kopyası | `APRS Link TX` | `APRSLinkTX.app` |
| `App/apps/aprslinked/` | `aprsedit/` kopyası | `APRS Link Ed` | `APRSLinkEd.app` |
| `App/apps/aprslink_profile.h` | `aprs_profile.h` kopyası | app adları `APRS Link*` | — |

Profil (çağrı işareti, SSID, konum, yol, sembol, yorum) orijinalinde olduğu gibi **APRS Link TX'in asset alanında** durur. APRS Link Ed bu profili config proxy ile `APRS Link TX` adını hedefleyerek yazar (`gen_assets.py` içindeki `TARGET`). Orijinal APRS TX profiliyle bağı yoktur; ilk kurulumda profil Ed ile yeniden girilir.

## Handoff protokolü (1 baytlık mesajlar, `aprslink_profile.h`)

Faz 1'de uygulandı:

| Kimden → kime | Mesaj | Anlamı |
|---|---|---|
| Link → Link TX | `{LINK_CMD_SEND}` (1 B) | Profildeki paketi gönder, sonucu Link'e döndür |
| Link → Link TX | mesajsız | Ayar ekranını aç (Link'te 0 tuşu); EXIT'te Link'e dön |
| Link TX → Link | `{sonuç, tx_state kodu}` (2 B, `LINK_RET_LEN`) | sonuç: `LINK_RET_SENT` 0 / `LINK_RET_DENIED` 2 / `LINK_RET_NOCALL` 3. Bunlar TX'in `ST_*` değerleriyle aynı (`_Static_assert`) |
| Link TX → Link | mesajsız | Ayar ekranından EXIT ile dönüş |
| Link TX → Link Ed | `APRS_HANDOFF_EDIT_RETURN` (mevcut) | Ed'den çıkınca TX'e dön |
| Link Ed → Link TX | mesajsız (mevcut) | TX ayar modunda açılır |

Link, `handoff_read` dönüş değerine bakarak ayırt eder: −1 menüden açılış, 0 ayar ekranından dönüş, 2 gönderim sonucu.

Kurallar:
- Link TX **her zaman** Link'e döner (`handoff("APRS Link", …)`). Link yüklü değilse `handoff` false döner ve TX menüye çıkar.
- Loader her handoff'ta tuşların bırakılmasını bekler. PTT'ye **dokunup bırakmak** yeterli; basılı tutulursa gönderim bırakıldığında başlar.
- Ardışık hızlı geçiş koruması (8 geçişte her biri 300 ms'den kısa) bizi etkilemez: gönderim ~1 s sürüyor.

## APRS Link (RX kopyası) — değişiklikler

1. **Tuşlar:** `MENU`/`PTT` gönderim isteği oluşturur. `0` Link TX'i ayar modunda açar. Diğer tuşlar (UP/DOWN, `*`, `1`, `2`, EXIT) aynen kalır.
2. **Akıllı kanal erişimi** (APRS DIGI'deki yöntem, `aprsdigi_app.c:220,257,412`) — **Faz 2'de yapıldı**:
   - İstek gelince `g.res = RES_WAIT` olur ve **alt satırda** `TX WAIT` kapsülü görünür.
   - Her 50 ms'lik aralıkta kanal kontrol edilir. Bu kontrol, meşguliyet yüzünden `house()` atlansa bile yapılır. Dilimleyicilerden biri preamble ya da frame içindeyse (`busy()`) **veya** squelch açıksa (`REG_0C` bit 1), boş kalma süresi sıfırlanır.
   - Kanal `100 + (rand32() & 127)` ms boyunca boş kalırsa `handoff("APRS Link TX", {LINK_CMD_SEND})` çağrılır ve app çıkar. Aralıklar 50 ms'lik olduğu için gerçek bekleme 150–250 ms arasında oluyor.
   - Zaman aşımı **yok**. EXIT isteği iptal eder; ikinci bir EXIT app'ten çıkar.
   - **Plandan sapma:** SQL 0 için özel bir durum yazılmadı. Squelch ayarını okuyan bir API yok; SQL 0'ı "taşıyıcı var" durumundan ayırt edemeyiz. DIGI gibi **SQL > 0 gerekir**; SQL 0'da istek süresiz bekler.
3. **Dönüşte sonuç gösterimi:** Açılışta `handoff_read` ile sonuç okunur. Alt satırdaki kapsülde `TX SENT`, `TX DENIED` ya da `NO CALLSIGN` görünür ve 5 s'lik ekran yenilemesinde silinir. Link TX yüklü değilse `NO LINK TX` görünür.
   - **Plandan sapma:** Kapsül durum çubuğunda değil, **alt satırda** (x=40, RSSI'nin sağında). Durum çubuğundaki `WAIT` kapsülü zaten "henüz paket yok" anlamında kullanılıyor ve orada yalnızca 4 karakterlik yer var.
4. **Metinler kod içinde (rodata)** tutuldu (`RES_TXT`, 72 B). Asset alanında yalnızca 8 B boş yer var.
5. **Boyut:** 3592 → **3992 B** (+400; 104 B boş). Hiçbir özellik çıkarılmadı. Dağılım: `listen` +200 (tuşlar ve kanal kontrolü inline edildi), `draw` +76, giriş fonksiyonu +32, `RES_TXT` 72.

## APRS Link TX (TX kopyası) — değişiklikler

1. Açılışta `handoff_read` ile komut okunur (**Faz 1'de yapıldı**):
   - `LINK_CMD_SEND`: `send()` çalışır (gönderim sırasında `TRANSMIT` ekranı görünür), sonuç `handoff("APRS Link", {status, deny}, 2)` ile döndürülür ve app çıkar. Bu modda **`cfg_save` yapılmaz**, yani her gönderimde flash'a yazılmaz.
   - Mesaj yok: mevcut ekran açılır (seviye `1`, twist `2`, görünüm `*`, Ed'e geçiş `0`, kaydırma). EXIT ayarları kaydeder ve `handoff("APRS Link", NULL, 0)` ile Link'e döner.
2. **Beacon zamanlayıcısı (tuş 3) kaldırılır** (onaylandı). Periyodik beacon gerekirse orijinal APRS TX kullanılır.
3. Ayar ekranında `PTT`/`MENU` ile doğrudan gönderim **kalır** (onaylandı): seviye/twist denemesi için kanal beklenmeden gönderilir, sonra ayar ekranında kalınır.
4. Config magic değeri **değişmez**: app config'i slot başına ve sahip adıyla tutulduğu için (`APP_CFG_OWNER`) orijinal TX ile karışmaz (Faz 0'da doğrulandı).

## APRS Link Ed (Edit kopyası) — değişiklikler

1. `gen_assets.py`: `TARGET = b"APRS Link TX"`.
2. Dönüş hedefi `APRS Link TX` olur (`aprslink_profile.h` sabiti).
3. Başka bir mantık değişmez.

## Fazlar

| Faz | İş | Bitti sayılma şartı |
|---|---|---|
| 0 | Üç klasörü kopyala, adları ve sabitleri değiştir, `aprslink_profile.h` oluştur | Üç app derlenir; davranış orijinalle aynı; orijinallerle yan yana kurulup çalışır |
| 1 | Link TX: komut okuma, gönder-ve-dön, EXIT → Link, zamanlayıcıyı kaldırma | Derlenir, boyut ≤ 4096 |
| 2 | Link: MENU/PTT/0, kanal erişimi, dönüş kapsülleri | Derlenir, boyut ≤ 4096, hiçbir özellik çıkmamış |
| 3 | Cihaz testi (aşağıda) | Kontrol listesi geçer |
| 4 | App README'leri, `notes/` güncellemeleri, sürüm 0.1 | — |

## Test planı

Önce yasal bir test frekansında, **en düşük güçte**; 144.800 MHz'e sonra geçilir.

1. Kurulum: üç `.app` yüklenir. İlk açılışta Link TX → `0` → Link Ed ile profil girilir.
2. Link'te PTT'ye dokun → `TX WAIT` → Link TX (`TRANSMIT`) → Link açılır, alt satırda `TX SENT` görünür, dinlemeye devam eder. SQL > 0 olmalı.
3. İkinci bir alıcıyla (orijinal APRS RX çalışan ikinci telsiz, FT3D ya da SDR + Direwolf) paketin çözüldüğü doğrulanır.
4. Kanal meşgulken bas (başka bir istasyon yayındayken) → gönderim kanal boşalana kadar bekler.
5. TX izni olmayan frekansta dene → `DENIED`, RX'e dönüş.
6. Ayar zinciri: Link → `0` → TX ayarları → `0` → Ed → EXIT → TX → EXIT → Link.
7. Gönderim sırasında RX'in kör kaldığı süre ölçülür (tahmin ~1.3–1.5 s: ~1 s paket + tuş bırakma bekleme + iki yükleme).

## Riskler ve açık noktalar

- Süresiz bekleme: squelch sürekli açık kalırsa (SQL 0, çok düşük SQL ya da yakında parazit) gönderim hiç başlamaz. Kullanıcı bunu `TX WAIT` kapsülünden anlar ve EXIT ile iptal eder.
- Paket yokken ve istek beklerken ekranda iki "WAIT" birden görünür: durum çubuğunda `WAIT` (henüz paket yok, orijinal RX'ten), alt satırda `TX WAIT`. Karışıklık yaratırsa ileride değiştirilebilir.
- **Çift gönderim — bilinen, kabul edilmiş sorun:** Link ana ekranında PTT basılı tutulunca bazen birden fazla gönderim oluyor; basılı tutma süresi uzadıkça sayı artıyor gibi. "200 ms bırakma koruması" denendi ama sorunu bitirmedi ve kullanıcının isteğiyle kaldırıldı. Sebep bilinmiyor. Geçici çözüm: PTT'ye kısa dokun.
- Flash aşınması: Link her gönderimde çıkıp `cfg_save` çağırıyor. Ancak flash sürücüsü (`py25q16.c:374`) içerik aynıysa yazmıyor, bu yüzden ayarlar değişmediyse flash'a yazılmıyor.
- Kanal kontrolü Link'te yapılıyor, gönderim ise TX yüklendikten sonra başlıyor. Arada geçen sürede (~100 ms + yükleme) kanal yeniden dolabilir. DIGI ile aynı risk; kabul edilebilir.
- `REG_0C` bit 1'in squelch durumunu gösterdiği DIGI'den alındı; Link'te ayrıca doğrulanacak.
- Upstream güncellemesinde orijinal RX/TX/Edit'teki düzeltmelerin kopyalara elle taşınması gerekir. Kopya hangi upstream sürümünden alındıysa PROGRESS'e yazılır.
- Fork public: app adında ya da kodda kişisel bilgi olmamasına dikkat edilir (çağrı işareti profildedir, kodda değil).
