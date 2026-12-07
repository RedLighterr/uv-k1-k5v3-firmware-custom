# PROGRESS.md

Proje ilerleme günlüğü. En yeni kayıt en üstte. Her task tamamlandığında buraya bir kayıt eklenir: ne yapıldı, hangi kararla, neyin **doğrulanmadığı**.

## 2026-12-08 — FPS Test commit + push

Kullanıcı: "fpstest'i de ayrı commit ile pushla". `App/apps/fpstest/` (kaynak, README, build) ayrı commit'le `origin`'e push'landı; yeniden derlendi: 1788 B, uyarı yok. TODO tablosundaki "cihazda denenmedi" düzeltildi (ölçümler 2026-12-07'de yapılmıştı).

## 2026-12-08 — Deep Delve commit + push

Kullanıcı: "delve'yi de farklı commit ile pushlayabiliriz". `App/apps/delve/` (kaynak, `gen_assets.py`, README, host testleri `test/`) ayrı commit'le `origin`'e push'landı; build çıktıları `.gitignore`'da. Güncel `lib` ile yeniden derlendi: 3984 B + 739 B asset, uyarı yok. Cihaz testi hâlâ kısmi (TODO.md). `fpstest/` dışarıda.

## 2026-12-08 — Melody Box'a Neyim Var Ki

> Sonuç: cihazda çalışıyor (kullanıcı); commit'lenip `origin`'e push'landı.

Kullanıcı: Med Cezir cihazda çalışıyor, "commit at" (commit `edafc853`); "Neyim Var Ki" piyano notası (6 ekran görüntüsü, ♩=90, 48 ölçü, iki porte de sol anahtarı). Ekran görüntüleri PyMuPDF ile büyütülüp elle okundu.
- 48 ölçünün hepsi aynı 4 ölçülük cümle. Sol el sekizlik arpej: C#m (C#3 G#3 C#4 G#3 E4 …), F#m (F#2 …), B (B2 …), A (A2 …). Sağ el: `C#5:4 E5:8 F#5:8 G#5:4 A5:8 G#5:8 | F#5:4. G#5:8 E5:4 D#5:8 C#5:8 | D#5:4 D#5:8 E5:8 F#5:4 A5:4 | C#6:2 E6:4 D#6:4`. Notada bazı sesler bemol yazılmış (Db, Ab), diyez olarak yazıldı; ölçü içinde değiştirici devam ediyor (3. ölçüde ikinci D de D#).
- Tek ses: giriş olarak 4 ölçü yalnız sol el arpeji, sonra sağ el melodisi 3 kez (altındaki arpej yok); loop bütünü tekrarlıyor. `melodybox/neyimvarki.py`, 16 ölçü, F#2–E6 (geniş şarkı). Melody Box asset **2753 B**. Commit'lenmedi.

**Düzeltme (aynı gün):** kullanıcı: "bar 4 sonuna kadar olan kısım notada yok" (sol el arpejini tek başına giriş yapmıştık). Giriş kaldırıldı: yalnız sağ el melodisi, notadaki gibi 48 ölçü (12 tekrar; ölçü numaraları notayla aynı). C#5–E6, artık dar şarkı. Melody Box asset **2969 B**. Arpej dosyada referans olarak duruyor, çalınmıyor.

**Doğrulanmadı**: cihazda; sayfa okuması (özellikle 4. ölçünün ek çizgili notaları C#6/E6/D#6).

## 2026-12-08 — Melody Box'a Med Cezir (akorlardan arpej)

> Sonuç: keman gibi hâli cihazda çalışıyor (kullanıcı), commit'lendi.

Kullanıcı: Ceza – Med Cezir'in akor + söz sayfasını gönderdi (C#m; C#m, G#m, F#m, B, E). Melodi yok (rap), bu yüzden `melodybox/medcezir.py` akorları kendi arpej düzenlememizle çalıyor: giriş 6 ölçü (C#m F#m C#m G#m C#m G#m, sekizlik), birinci kıta 15 ölçü (söz satırı başına bir ölçü, satırda birden çok akor varsa ölçü eşit bölünüyor, on altılık), nakarat "Kanadımı kırdılar…" 4 satır ×2, iki kez (sekizlik, üst ses vurgulu), kapanış C#m. Ölçüler kodla üretiliyor (`bar()`, `CHORD` voicing tablosu). 84 BPM, F#2–D#5 (geniş şarkı). Melody Box: 3052 B + **3174 B asset** (3840'tan 666 B boş). Commit'lenmedi.

**Düzeltme (aynı gün):** kullanıcı "biraz garip" dedi, şarkının künyesi G#m, 167 BPM. Ton G#m olduğu için kapanış C#m yerine **G#m** (tonik; C#m onun iv'ü), tempo **84** (167'nin yarısı: bizim bir ölçümüz şarkının iki ölçüsü; satır başına bir ölçü varsayımıyla 92 biraz hızlıydı).

**Keman gibi (aynı gün):** kullanıcı: "şarkı aslında kemanda çalınmış gibi sürekli notalar". Arpej kaldırıldı: her ölçü iki yarımlık (birden çok akorlu ölçüde akor başına bir nota), hepsi **legato + vibrato**. İlk nota bir öncekine en yakın akor sesi (yumuşak ses yürüyüşü), ikincisi akorun bir sonraki sesi; yön her ölçüde dönüyor (inip çıkan cümleler). Kıta G#4–G#5, nakarat C#5–C#6 (daha tiz), kapanış G#4 birlik. Bas yok: aralık 31 yarım sesin altında kaldığı için vibrato kullanılabiliyor (geniş şarkıda efekt yok). Melody Box asset **2448 B**.

**Doğrulanmadı**: cihazda; şarkının tanınır olup olmadığı (yalnızca akorlar şarkıdan; ölçü başına satır varsayımı, gerçek akor süreleri bilinmiyor); tempo.

## 2026-12-08 — Melody Box commit

Kullanıcı: 3 şarkılı Melody Box cihazda çalışıyor, "commit at". Commit: çok şarkılı + pencereli çalar, geniş şarkı modu, Melody 3, Melody Box (Melody 1, Melody 2, Moonlight 3), dokümanlar. `delve/` ve `fpstest/` commit'e girmedi (ayrı işler).

## 2026-12-08 — Moonlight 3 cihazda çalışıyor; Melody 3 Melody Box'tan çıktı

Kullanıcı: Moonlight 3 cihazda çalışıyor (pencereli çalar ve geniş şarkı modu da böylece doğrulandı). "Melodi 3'ü Melody Box'tan kaldırabiliriz": liste artık Melody 1, Melody 2, Moonlight 3 (3052 B + 2233 B asset). Melody 3 ayrı app olarak duruyor. Config'teki şarkı başına tempo sıraya bağlı: Melody 3 için kaydedilmiş bir tempo varsa Moonlight 3'e geçer (bir kez elle düzeltilir). Kullanıcı Ceza – Med Cezir'i de istedi; notası/tab'ı yok, istendi. Commit'lenmedi.

## 2026-12-08 — Melody Box'a Moonlight 3 (serim); çalar notaları pencereyle okuyor

Kullanıcı: Ay Işığı Sonatı 3. bölüm PDF'i (MuseScore, 10 sayfa, 200 ölçü); "önce serim, sonra tamamı". Serim (ölçü 1–64, birinci volta dahil; tekrarı loop yapıyor) Melody Box'a 4. şarkı oldu. Commit'lenmedi.
- **Notalar PDF'ten otomatik okundu** (scratchpad'de bir OMR betiği, PyMuPDF; repoya girmedi): MScore font glifleri (nota başı, değiştirici, nokta, sus, bayrak, anahtar) + vektör çizimler (porte çizgileri, saplar, kirişler, ek çizgiler). Her an çalan **en tiz nota** (iki el birlikte) alındı: sağ elin arpejleri ve teması, sağ el susarken (arpej ölçülerinin 1. vuruşu) sol elin basları. Süsleme notaları ve triller yok. 64 ölçünün hepsi 4/4 toplam kontrolünden geçiyor. Zor kısımlar: ikili aralıklarda yana kaymış nota başları (sapın yönü başa göre değil sapın ucundaki başa göre bulunuyor), sistemler arası ek çizgili notalar, notanın birkaç pt sağına ortalanmış susler.
- `melodybox/moonlight.py`: `SONG = song("MOONLIGHT 3", 144, 48, BARS)`, 624 nota, G1–E6 (58 yarım ses).
- **Geniş şarkı** (`lib/melody_assets.py`, `song_t.flags` `SONG_WIDE`): 31 yarım sesi aşan, efektsiz şarkıda nota baytı bit 0–5 perde (63'e kadar), bit 6 legato. Efektli geniş şarkı build'de reddediliyor.
- **Çalar notaları pencereyle okuyor** (`lib/melody_player.h`): şarkının tamamı stack'e okunmuyor (`DATA_MAX` kalktı). Stack'te nota tablosu (`TAB_MAX` × 2 B) + 128 notalık pencere (256 B); çalan nota en az 16 nota geride, 64 nota ileride kalacak şekilde pencere `asset_read` ile yeniden okunuyor. Stack kullanımı şarkı boyundan bağımsız (~380 B; eskiden blok kadar, 388 B). Firmware'in boş stack'i ölçülmediği için bu yol seçildi; 200 ölçülük tam sürüm de böyle sığar.
- Pencere mantığı Python'da simüle edildi: 4 şarkıda piano roll'da hiçbir görünen nota pencere dışında kalmıyor; Moonlight'ta tur başına ~12 okuma.
- Boyutlar: Melody Box **3052 B + 2650 B asset**; Melody 1–3 **2972 B** (+419/417 B). Eski üç şarkının veri bloğu bayt bayt aynı (`flags` = 0).

**Doğrulanmadı**
- Cihazda hiçbiri. Moonlight: G1–A1 gibi çok pes basların küçük hoparlörde duyulup duyulmadığı; 144 BPM'de on altılıkların (≈104 ms, 20 ms boşluk) netliği; pencere yeniden okunurken (çalma sırasında `asset_read`) ritimde takılma olup olmadığı.
- OMR çıktısı yer yer görüntüyle karşılaştırıldı, tamamı değil (ör. ölçü 7'deki çift C#4, 22–24'teki tekrar notaları).

## 2026-12-07 — Melody Box: üç şarkı tek app'te, listeden seçmeli

Kullanıcı: "seçmeli hale getir, üçünü de koy". Commit'lenmedi.
- **Çalar çok şarkılı oldu** (`lib/melody_player.h`): şarkı bilgisi derleme sabiti değil, asset'teki dizinden (`SONGS`: şarkı başına 16 B `song_t`: blok yeri/boyu, nota sayısı, toplam tick, tablo boyu, en pes nota, ölçü sayısı, anakrüz, varsayılan tempo, piano roll ölçeği) ve başlıklardan (`T_TITLE`, büyük harf, ≤14 karakter) okunuyor. Yalnızca seçilen şarkının bloğu stack'e okunuyor (`DATA_MAX`).
- Liste ekranı: UP/DOWN seç, MENU çal, 1–9 doğrudan, EXIT çık. Çalarken EXIT listeye döndürüyor. Durum çubuğunda listede app adı, çalarken şarkı adı.
- Config 16 B: magic `0x6E`, loop, son şarkı, şarkı başına tempo (ilk 13 şarkı). Eski tek şarkılı config'ler (magic `0x6D`) varsayılana dönüyor.
- Tek şarkılı app'ler aynı kodla: `SONG_COUNT == 1` ise liste yok, doğrudan çalıyor, EXIT çıkıyor.
- `lib/melody_assets.py`: `song(title, bpm, pickup, bars)` + `build(guard, songs)` (eski `melody()` yerine). Her tek şarkılı app modül düzeyinde `SONG` tanımlıyor; `melodybox/gen_assets.py` üçünü import ediyor (notaların tek kopyası).
- Boyutlar: tek şarkılı app'ler 2124/2136 → **2756 B** (+~620 B: çalışma anı alanları, liste, config; RAM değişkenleri de bütçeye sayılıyor), asset +31 B. **Melody Box 2836 B + 1253 B asset.**
- Doğrulama: Melody'nin şarkı bloğu ilk (cihazda test edilen) sürümle byte byte aynı; Melody Box'taki üç blok tek şarkılı app'lerdekilerle aynı; dizin alanları beklenen değerlerde (`od` ile okundu).

**Doğrulanmadı**
- Hepsi cihazda: liste, geçişler, kayıt; tek şarkılı app'lerin yeni sürümü.

## 2026-12-07 — Melody/Melody 2 commit; Melody 3 (efektsiz)

Kullanıcı: ikisi de cihazda çalışıyor, commit at. Commit `0deccf5c` (push yok): `lib/`, `melody`, `melody2`, CLAUDE.md, notlar. `delve` ve `fpstest` dışarıda bırakıldı (cihaz testleri sürüyor, istenmedi). Notlar dosyası bütün olarak girdi; içinde onların kayıtları da var.
- **Melody 3** (`App/apps/melody3`): Melody 2'nin efektsiz hâli. `gen_assets.py` notaları `melody2/gen_assets.py`'den import ediyor ve `/...` bayraklarını siliyor; notaların tek kopyası var. Bend + bırakma çiftleri yazılı perdeden iki nota oluyor. 2136 B + 386 B asset. Kontrol: 162 notanın hiçbirinde bayrak biti yok (Melody 2'de 51).
- **Soru: bir app'e kaç şarkı sığar?** Sınır asset alanı, 3840 B (`APP_ASSET_MAX`). Şarkı başına nota 2 B + nota tablosu ~50–60 B; bu uzunlukta (~386 B) ~9 şarkı. Kodda ~1960 B boş, şarkı seçimi için yeterli. Çalar şu an tek şarkılı; çok şarkı için seçim ekranı + yalnızca seçilen şarkıyı stack'e okuma gerekir. Yapılmadı.

**Doğrulanmadı**
- Melody 3 cihazda.

## 2026-12-07 — Melody 2 (gitar solosu); ortak melodi çalar (lib)

Kullanıcı Melody'yi cihazda denedi: "çalışıyor". İkinci bir nota sayfası verdi (gitar tab'ı, ♩=120, 33 ölçü: tapped/semi harmonikler, bend'ler, vibrato, P.M., triole'ler) ve bunu ayrı app olarak istedi. Commit'lenmedi.
- **Ortak çalar:** Melody'nin kodu `lib/melody_player.h`'a, nota ayrıştırıcı `lib/melody_assets.py`'ye taşındı. Her melodi app'i artık `gen_assets.py` (BARS) + 3 satırlık `<app>_app.c`. Taşımadan hemen sonra Melody'nin `.bin`'i ve asset'i, cihazda test edilen sürümle **byte byte aynı** çıktı (`cmp`).
- **Efektler (çalara eklendi):** nota baytının boş 3 biti kullanıldı. bit 5 legato (nota sonunda 20 ms sessizlik yok), bit 6–7: bend +1 / +2 yarım ses (128 ms'de kayarak çıkar, sonra kalır) ya da vibrato (±çeyrek ton, 128 ms periyot, `el & 127` ile bölmesiz). Efekt her 10 ms'de yalnızca REG_71'e yazılıyor. Bend + bırakma = iki nota. Notasyon: `/b /B /v /l`. Ayrıca `t4` ve çift nokta (`2..`) eklendi.
- Piano roll yüksekliği şarkının aralığına göre ölçekleniyor (en fazla 1,5 px/yarım ses). Melody'de değişmedi (aynı 1,5 px); Melody 2 (D4–G6, 30 yarım ses) ≈1,1 px.
- Durum çubuğundaki `LOOP` başlık uzunluğuna göre konumlanıyor (Melody'de yine x=32).
- Boyutlar: **Melody 1992→2124 B** (efekt kodu, +132 B; asset aynı 388 B), **Melody 2: 2136 B + 386 B asset**, 162 nota.
- Melody 2'de çalınmayanlar: slide'lar, P.M., aksan/staccato, 18. ölçünün ¼ ton bend'leri (½ olarak çalınıyor). Harmonikler yazıldıkları perdeden. Bend'li notada vibrato yok (nota başına tek efekt).

**Doğrulanmadı**
- Melody'nin yeni sürümü cihazda (efektsiz şarkıda davranış aynı olmalı, ama kod değişti).
- Melody 2 cihazda: bend/vibrato kulağa doğru geliyor mu, legato geçişleri tıklıyor mu.
- Okuma belirsizlikleri: 1–7. ölçülerdeki harmonik perdeleri (G6/F6/E6/D6 okundu), 9. ölçü P.M. notaları (D4 A4 G4), 11. ölçü triole ritmi, 13. ölçü alt notalar (F4/D4), 16–17. ölçü ritmi ve 17'deki ♭/♮ dizisi (Db6/D6 okundu), 21. ölçü ikinci nota (B5), 26/28. ölçü P.M. notası (A4).

## 2026-12-07 — Melody: nota sayfasından melodi çalan app

Kullanıcı bir nota sayfası (re minör, 4/4, sol anahtarı altında 8, 33 ölçü) verdi ve bunu çalan bir app istedi. Commit'lenmedi.
- `App/apps/melody/` (`Melody` v0.1): **1992 B + 388 B asset**, uyarı yok. Yalnızca alım, TX yok.
- Notalar `gen_assets.py`'de ölçü ölçü yazıldı (`BARS`). Derleme her ölçünün 4/4'e (ilk ölçü 1/8'lik anakrüz) tuttuğunu kontrol ediyor; 32 ölçünün hepsi tuttu. 170 nota.
- `lib/music.h`'ın şarkı formatı yetmedi: D4 yok (E4'ten başlıyor), 5/16'lık bağlar ve triole 16'lıklar yok. Bu yüzden yalnızca ton üreteci (`mus_enable/mus_tone/mus_mute`) kullanıldı, sıralayıcı app'in kendi kodu. Format: {perde, tick} çiftleri, 1 tick = 1/48 birlik, bağlı notalar birleştirilmiş. Kütüphaneye dokunulmadı, yalnızca `lib/README.md`'deki kullanıcı listesine eklendi.
- Tek sesli: 29. ölçüde yalnızca üst ses çalınıyor. Nota sayfasında yazılı perdeden çalınıyor (D4–C6); "8" anahtarının gerçek oktavına inilmedi, küçük hoparlörde daha iyi duyulsun diye.
- 33. ölçü 14. ölçünün aynısı ve sayfa orada bitiyor: çalınmıyor, şarkı 32. ölçüde bitiyor (loop açıksa baştan).
- Ekran: ölçü no/toplam, BPM, kayan piano roll (çalan nota kalın, ölçü çizgileri noktalı), ilerleme çubuğu, durum + nota adı.
- Tuşlar: MENU çal/duraklat, `*` baştan, UP/DOWN tempo ±5 (40–240, varsayılan 100), `1` loop; tempo ve loop kaydediliyor.

**Doğrulanmadı**
- Cihazda: ses, tempo doğruluğu, ekran kayması, tuşlar.
- Nota okuması görüntüden yapıldı. Belirsiz yerler: 29. ölçü üst sesin perdesi (A5/Bb5 okundu), 31. ölçünün ritmi (G5 4. + A G F triole + G5 4. + A5 8 okundu), 5. ölçü sonundaki 8'lik (A4 okundu).
- Tempo sayfada yazmıyor; 100 BPM tahmin.

## 2026-12-07 — Deep Delve: yön düzeltmesi, kamera, müzik; ortak kütüphane (lib)

Kullanıcı cihazda denedi: yukarı/aşağı ters; her adımda ekran kaydığı için ghosting göz yoruyor. Ayrıca sordu: app'ler arası köprü nasıl çalışıyor, framework ayrı app olabilir mi, müzik yapılabilir mi. Her konu ayrı soruldu. Commit'lenmedi.
- **Yön:** `2` yukarı, `8` aşağı (tuş takımındaki gibi).
- **Kamera:** kullanıcının seçimi ölü bölge. Görünümün 4–11. sütunları ve 2–3. satırları içinde ekran sabit; dışına çıkınca 1 kare kayıyor. Tuğla duvar kaldı (kullanıcı tercihi).
- **Köprüler (kaynaktan):** RAM'de aynı anda tek app var. `handoff` mevcut app'i kapatıp hedefi yüklüyor; yalnızca ≤32 B mesaj ve 16 B config taşınıyor. Bir app başka bir app'in fonksiyonunu çağıramaz. Loader ekran tamponuna dokunmuyor (~1 KB gizli kanal), ama belgelenmemiş.
- **Framework kararı:**
  - Ortak kod kaynak kütüphanesi olarak `App/apps/lib/` altında, header-only.
  - Büyük ekranlar (dükkan, envanter) gerekirse ayrı app + handoff; oyun 32 B + kayıttan kendini kurar.
  - Küçük hesaplar (kritik vb.) kütüphanede kalır.
  - Kullanıcının "hesap app'ine gidip gelme" fikri tartışıldı; seçilen: yalnızca büyük ekranlar ayrı app.
  - Kurallar `lib/README.md`'de, özeti CLAUDE.md'de.
- **Müzik:** `lib/music.h`.
  - Hell Maze yöntemi: ton üreteci bir kez hazırlanıyor, nota için yalnızca REG_71 frekansı ve REG_50 sessize alma yazılıyor, oyun beklemiyor.
  - Şarkı formatı 1 bayt/nota (3 bit süre + 5 bit perde, E4–A6) ve bir birim ms.
  - Efektler 2'nin kuvveti uzunlukta kayma; bölme yok.
  - `lib/music_assets.py` okunur nota yazımından asset üretiyor.
  - Deep Delve'de özgün başlık, zindan (döngü) ve ölüm melodileri ile 7 efekt (vuruş, hasar, öldürme, eşya, iksir, seviye, merdiven).
  - `1` aç/kapa; ayar kayıtta (`save_t.snd`), ilk seferde kapalı.
- **Boyut:** müzikle 4484 B'a çıktı (+388 taşma). Sıkıştırıldı, **3984 B** oldu (112 B boş):
  - 8-bit yereller `int`/`unsigned` yapıldı.
  - Kamera tek bir `follow()` fonksiyonuna indi.
  - Canavar hareketi `step()` ile yazıldı.
  - Başlık ve ölüm ekranları `line()` ile çiziliyor; başlıkta seviye gösterilmiyor.
  - Asset'ler tek okumayla yığına alınıyor.
  - Efekt kayması bölme yerine kaydırmayla hesaplanıyor.
- **Host testi:** 66.000 kat; 3 şarkının sonu/döngüsü ve efektin bitişi; 900.000 tur rastgele oyun (ses aç/kapa dahil); hatalı yazmaç yazımı yok. Test 120 sn sınırıyla çalışıyor (bir çalıştırma 5 dk'yı aşmıştı; tekrarında süre içinde bitti, sebebi bulunamadı).

**Doğrulanmadı:** cihazda ses (yüksekliği, notaların temizliği), çıkışta alıcının geri gelmesi, kameranın ghosting'e etkisi.

## 2026-12-07 — Deep Delve: zindan oyunu

Kullanıcı kendi oyunumuzu istedi: zindan kaşifi, RPG öğeleri ve kayıt sistemiyle. Kararlar soru-cevapla alındı: ölünce **son kayıttan devam**, **8×8 sprite + kayan harita**, **İngilizce** metinler. Commit'lenmedi.
- **Kısıt:** app kayıt alanı yalnızca **16 B** (`APP_CONFIG_LOCAL_MAX`). Bu yüzden harita kaydedilmiyor; kat `tohum × derinlik`ten deterministik üretiliyor. Kayıt, merdivende alınan checkpoint (sürüm, derinlik, tohum, seviye, HP, XP, altın, silah, zırh, iksir, en derin). Devam ya da ölüm → katın başı.
- `App/apps/delve`:
  - 3624 B kod, 559 B asset (16 sprite, 8 canavar, metinler).
  - Harita 32×18 (576 B), sprite ve canavar tabloları `app_main` yığınında. AF Scope yığında 1280 B tutuyor, emsal var.
  - Kat: 8 oda + L koridor. Görüş: 3 kare açılıyor, canavarlar 5 karede görünüyor ve kovalıyor.
  - Tuşlar 2/4/6/8, 5, 0 iksir, MENU merdiven.
- **Host testi** (`test/run.sh`, ASan/UBSan): 66.000 kat (kenar duvar, merdiven erişilebilir, canavar yerleşimi, determinizm) ve 900.000 tur rastgele oyun. Temiz.
- Bilinen: kayıt yalnızca EXIT ile flash'a yazılıyor (firmware kuralı). Oyun içindeyken telsizi kapatmak son çıkıştan beri inilen katları kaybettirir.

**Doğrulanmadı:** cihazda hiçbir şey: sprite'ların okunurluğu, tuşlar, denge.

## 2026-12-07 — FPS Test app'i; işlemci saati ve LCD hızı incelemesi

Kullanıcı: SystemInfo 48 MHz diyor, 72 MHz'e çıkarılabilir mi? Oyunlar ~5 FPS gibi görünüyor. Commit'lenmedi.
- **72 MHz:** PY32F071 donanım olarak destekliyor (HSI 24 MHz × PLL ×3, flash 2 bekleme döngüsü). Ama saati bootloader kuruyor (`Core/Src/main.c:70`) ve her şey 48 MHz'e göre ayarlı: SysTick/`delay_ms`, arka ışık PWM'i, ses zamanlayıcısı, UART, ADC, flash zamanlaması, LCD SPI. Firmware'e dokunmadan kalıcı olarak yapılamaz; kazancı da az. RCC yazmaçları güç kesilince sıfırlandığından app içi geçici "turbo" kalıcı iz bırakmaz. Yapılmadı.
- SystemInfo'daki 48 değeri koda sabit yazılmış (`sysinfo_app.c:330`), ölçülmüyor.
- **LCD:** SPI1 bölücüsü `DIV64` (750 kHz). Firmware'e göre tam ekran gönderimi 11 ms sürüyor. K5Viewer bağlı değilken `blit_full` ek gecikme eklemiyor. Oyun döngüleri 20–40 ms bekliyor, yani 25–50 kare/s. Görülen "5 FPS" muhtemelen oyunların adım hızından (Snake 120 ms'de bir hücre) ve STN LCD'nin yavaş tepkisinden kaynaklanıyor.
- **FPS Test** (`App/apps/fpstest`, 1788 B, uyarı yok):
  - Her karede kayan 16×16 bir blok.
  - Kare süresi 0–999 ms (0 = max); `cycles_48mhz` ile zamanlanıyor çünkü `delay_ms` 10 ms çözünürlüklü.
  - Adım 1–9 px.
  - Saniyede bir ölçülen fps, kare süresi ve blit süresi gösteriliyor.
  - Run ekranında UP/DOWN ile ±1 ms (basılı tutunca tekrar). MENU'de rakamla giriş. Ayar kaydediliyor.
  - Yazmaçlara dokunmuyor.

**Cihaz testi (kullanıcı, 2026-12-07):** `max`ta blit **12 ms** (tahmin 11 ms), **83 fps** (≈ 12,05 ms/kare). Kare süresinin neredeyse tamamı blit; çizim, tuş okuma ve metin ihmal edilebilir. Blok belirgin izli, yaklaşık 3 blok boyu iz bırakıyor. Darboğaz ekran hattı değil, LCD'nin piksel tepkisi. SPI hızlandırma ve 72 MHz netliği artırmaz.

**Doğrulanmadı:** LCD tepki süresinin ölçümü, tuşlar, ayar kaydı.

## 2026-12-07 — Range Test planı

Kullanıcı: iki telsizde aynı app olsun; biri PTT'ye basınca ping atsın, diğeri hemen cevap versin, gidiş-dönüş süresinden mesafe ölçülsün. Plan yazıldı: [RANGE_TEST_PLAN.md](RANGE_TEST_PLAN.md). Kod yazılmadı.
- Değerlendirme: 1 µs gidiş-dönüş hatası = 150 m. BK4829 FSK modemi 1200 bps (bit = 833 µs); paket sonu ile zaman ölçmek tahminen ±7–15 km hata verir.
- Önerilen "başka yol": paketten sonra saf bir ton gönderilir, alıcı bunu `af_capture` ile zaman damgalı örnekler ve tonun fazını ölçer (teorik ~0,3 µs). Aynı ton, işlemci saatini kalibre etmeye de yarar. Pong'a B'nin bekleme süresi yazılır ve iki telsiz yan yana iken 0 m kalibrasyonu yapılır.
- Kaynaktan öğrenilenler:
  - v6.3.0 BEAM2: `beam_send/rx` NULL; FSK'yı app kendisi sürüyor.
  - `beam_prepare` sabit bir kanal kullanıyor; biz VFO frekansını kullanacağız.
  - İşlemci saatini bootloader kuruyor, kaynağı bilinmiyor (`Core/Src/main.c:70`). HSI ise %1'e varan hata olabilir.
- Uygulamada önce bağlantı testi yapılacak (iki yönlü RSSI, kayıp). Mesafe ölçümü deney ve karar noktalarıyla ilerleyecek.

**Doğrulanmadı:** tablodaki tüm kesinlik tahminleri, ton üretecinin başlangıç fazının tekrarlanabilirliği, saat kaynağı, 4 KiB'a sığma.

## 2026-12-07 — Fikir havuzuna yeni app'ler

Kullanıcıyla yeni app fikirleri konuşuldu. Upstream'de zaten olanlar elendi (APRS, AIS, ACARS, POCSAG, SSTV, radyosonda, CW, FoxHunt, Sig Finder, AF Scope/Spectro, ToneCall, Beacon). TODO fikir havuzuna iki fikir eklendi:
- **DTMF / SelCall Decoder**: BK4829'un donanım dedektörü kullanılacak (REG_24). Upstream'de alım tarafı yok.
- **Anten hesaplayıcı**: saf hesap aracı.

Kod yazılmadı. Diğer öneriler eklenmedi: aktivite kaydedici, bant planı, MDC1200, Morse eğitmeni, gürültü taraması. Kullanıcıya göre bunların çoğu zaten mevcut.

## 2026-12-07 — CSS Scan: boş frekanslarda takılma

Kullanıcı: "aşırı yavaş; sinyal gelmeden tone kontrolü yapmasın". Commit'lenmedi.
- **Teşhis:** Adımlar hızlı, ama tarama boş frekanslarda duruyordu. Eşik `squelch açılma − 8` (−4 dB) idi. Firmware bu payı bir gürültü tabanı takibiyle birlikte kullanıyor; bizde o takip yok. Frekans değişiminden sonraki gürültü eşiği geçiyordu. Durunca da "sinyal bittikten 2 s sonra devam" kuralı işliyordu, ama squelch hiç açılmadığı için her yanlış duruş 2 s sürüyordu. CSS okuma zaten squelch'e bağlı; kullanıcının "ton kontrolü" sandığı şey bu bekleme.
- **Düzeltme:**
  - `SQ_MARGIN` 8 → **0**: adım, squelch açılma seviyesinin kendisinde duruyor.
  - Yanlış duruşta hızlı devam (`FALSE_MS` 400): durunca `quietAt` önceden yaşlandırılmış olarak kuruluyor (`t0 − (RESUME_MS − FALSE_MS)`). Squelch açılmazsa 400 ms sonra devam ediliyor; açılırsa sıfırlanıyor ve sinyal bitince normal 2 s bekleniyor. Ek bayrak gerekmedi.
  - Yer: `| 1u` kaldırıldı (değer pratikte 0 olamaz), `PTT: scan` → `PTT scan`.
- Boyut **4096 / 4096 B (0 B boş)**. Testler 0 hata. **CSS Scan'de artık hiç yer yok**: bir sonraki değişiklik ancak bir şey çıkararak ya da metinleri asset'e taşıyarak yapılabilir.

**Doğrulanmadı (cihaz)**
- Eşiğin squelch seviyesinde olmasıyla zayıf sinyallerin kaçıp kaçmadığı; tarama hızının yeterli olup olmadığı.

## 2026-12-07 — CSS Scan: 10 Hz giriş (PMR446), hızlı tarama, tampon taşması

Kullanıcı: PMR446 kanalları 446.00625, 446.01875… gibi 6.25 kHz kaydırılmış; kHz girişiyle "sondaki sayılar" yazılamıyor. Ayrıca "tarama aşırı yavaş, telsiz normalde nasıl yapıyor?". Commit'lenmedi.
- **10 Hz giriş:** Rakamlar `XXX.XXXXX` MHz kalıbını soldan dolduruyor, eksikler sıfır. Bu doğrudan 10 Hz birimindeki frekans (`44600625` = 446.00625; 9 rakamla 1 GHz ve üstü). `EDIT_MAX` 9, `commitEdit`'te ×100 yok.
- **5 ondalıklı gösterim:** `putFreq` → `446.00625`. Küsurat + 100000 yazdırılıyor ve baştaki "1" noktaya çevriliyor, böylece sıfırlar korunuyor ve döngüye gerek kalmıyor. Bu, kodu **4092 → 4016 B**'a indirdi. Satır 2'deki aralık (19 karakter) normal fonta sığmadığı için tararken `Scanning` yazıyor; aralık menüde.
- **Bulunan hata: liste satırında tampon taşması.** CSS Scan'de `g.s[24]` struct'ın son alanı. Satır `>` + frekans + ton + 21. sütuna boşluk + `x` + sayaç + NUL olduğu için sayaç ≥ 10'da 25–26 bayt ediyordu; taşma overlay'in sonuna, muhtemelen firmware RAM'ine yazıyordu. Düzeltme: satır iki `print_tiny` çağrısı, sayaç sabit x=88'de (`COUNT_X`); tampon en fazla 21 + NUL. CSS Finder / RL'de bu sorun yok (15. sütun).
- **Hızlı tarama:** firmware'in `chFrScanner.c` ve Spectrum3D'nin `measure()` yöntemi. `stepRssi()`: glitch göstergesi (REG_63) < 200 olana kadar en fazla 50 okuma, ilk RSSI okuması atılıyor, sabit gecikme yok. `scanBatch()`: 50 ms boyunca art arda adım; eşiği geçen adım 1 ms sonra yeniden ölçülüyor (gürültü sıçraması elenir), doğrulanırsa duruluyor. Paketler arasında tuş ve ekran. Atlama ve sinyal sonrası devam artık frekansı kendisi ilerletmiyor (`g.stopped = false`), bir sonraki paket ilerletiyor; önceden bu durumlarda bir frekans fazladan atlanıyordu. Önceki yöntem: adım başına 40 ms + döngü yükü (≈ 20 adım/s).
- Boyut **4088 B (8 B boş)**. Testler: `scan`'a PMR testi (446.00625 → 446.19375, 12.5 kHz, 15 adımda kanal 16, sonra başa dönüş), 5 ondalık biçim ve 10 Hz giriş eklendi; 0 hata.

**Doğrulanmadı (cihaz)**
- Gerçek tarama hızı; glitch beklemesiyle RSSI'nin K1'de güvenilir olduğu (Spectrum3D aynı yöntemi kullanıyor); PMR kanalında durup ton çözme.

## 2026-12-07 — CSS Scan: RSSI ile durma, PTT tetik

Kullanıcı cihazda denedi. İki sorun bildirdi: (1) sol altta RSSI sabit −132 dB, (2) hiçbir ayar yapılmadan tarama hemen başlıyor; "tetik tuşu mu yapsak, mandal olabilir". Commit'lenmedi.
- **Teşhis (1):** Tarama, adımın sonunda squelch biti (REG_0C bit 1) açılınca duruyordu. Ama squelch'in kendi gecikmeleri var ve 40 ms'lik adımda oluşamıyor, bu yüzden tarama hiç durmuyordu. Ekrandaki RSSI de hep frekans yeni değiştiği anın gürültüsüydü (≈ −132 dB). Firmware'in hızlı tarayıcısı (`app/chFrScanner.c`) sinyali **RSSI ile** tespit ediyor: glitch beklemesi, RSSI iki kez okunup ilki atılıyor (`ScanFastReadRssi`), eşik `SquelchOpenRSSIThresh − 8` (`SCAN_FAST_SQUELCH_MARGIN`). Ayrıca `driver/bk4829.c` kontrol edildi: frekans yazma (REG_38/39) bizim `tune()` ile aynı; RSSI `REG_67 & 0x1FF`; squelch açılma eşiği `REG_78 <15:8>`, aynı birimde.
- **Düzeltme (1):** Tararken `REG_67` iki kez okunuyor (ilki atılıyor). `RSSI + 8 ≥ g.thr` ise duruluyor. `g.thr` açılışta, herhangi bir frekans değiştirmeden önce `REG_78 >> 8`'den (VFO'nun squelch ayarı) alınıyor. Durunca squelch biti eskisi gibi CSS okumayı ve hoparlörü kontrol ediyor; squelch 2 s kapalı kalınca devam ediliyor. Glitch beklemesi eklenmedi (yer yok); 40 ms bekleme bunun yerini tutuyor.
- **Düzeltme (2):** App açılınca **taramıyor**: VFO frekansında bekliyor (`g.f = rx_freq`, `rearm()`), satır 2'de `PTT: scan` yazıyor. **PTT** taramayı başlatıp durduruyor (app hiç yayın yapmıyor). Menüdeki Scan satırı da aynı işi görüyor. Tuş panelinde `PTT scan on/off` satırı var (asset).
- **Yer:** 4116 B oldu (+20). Kesintiler: liste sayacındaki 999 sınırı kaldırıldı (16 bit, ulaşılmaz), "No tones yet" → "No tones", bant kontrolünden 18 MHz alt sınırı çıkarıldı (6 basamağa sıfır tamamlama sayesinde baştaki sıfırlar yazılmadan 100 MHz altına inilmiyor). Sonuç **4092 B (4 B boş)**, asset 582 B. Testler 0 hata.

**Doğrulanmadı**
- RSSI eşiğiyle taramanın sinyallerde gerçekten durduğu; eşiğin (squelch − 4 dB) çok mu hassas, çok mu sağır olduğu.

## 2026-12-07 — CSS Scan: tarama ayrı app (Faz 2 + 3)

Faz 1 commit'lenip push'landı (`c0d91a7c`). CSS Scan commit'lenmedi.
- **Sınır sorunu:** Faz 2 (mini menü, Start/End girişi, config) CSS Finder'a eklenince kod **4244 B** oldu (+148 B fazla).
  - API pointer'ı yerel değişkende tutuldu (awk betiğiyle 11 fonksiyon): −68 B.
  - Derleyici inline bayrakları denendi; hiçbiri küçültmedi.
  - Fonksiyon boyutları `nm --size-sort` ile ölçüldü (inline kapalı): Faz 2 ≈ 1.1 KB tutuyordu; `drawMenu` 268, `menuKey` 204, `putFreq` 100, `commitEdit` 100, `putEdit` 88, `bandOk` 84.
- **Kullanıcı kararı:** "tarama ayrı app olsun". CSS Finder Faz 1 haliyle kaldı (`git checkout`, 3084 B). Faz 2 çalışması `App/apps/cssscan/`'e kopyalandı:
  - Adı `CSS Scan`, başlığı `CSS SCAN`, dosyası `CSSScan.app`.
  - Asset başlığı `cssscan_assets.h`, testleri `test/`.
- **Tarama motoru:**
  - `tune()`: REG_38/39 + `rearm()` (REG_30 kapat/aç, REG_51 tarama modu).
  - `scanNext()`: adım, aralık sonunda başa dönme, kilitlileri atlama.
  - `skipFreq()`: `3` atla, `9` kilitle (en fazla 8).
  - Ana döngü: tararken her 40 ms'de (`SCAN_DWELL_MS`) squelch okunuyor; açıksa duruluyor; durunca 200 ms'de bir CSS okunuyor; squelch 2 s kapalı kalınca devam ediliyor.
  - Liste kaydında frekans var; aynı ton farklı frekansta ayrı kayıt. VFO'ya `rx_frequency` + ton yazılıyor.
  - Ekranda tararken büyük rakamlarla frekans (`draw_frequency`), satır 2'de aralık; listede `145.500 88.5 Hz x3`, alt satırda o anki frekans.
  - Başlangıçta tarama açık.
- **Sığdırma** (tarama motoruyla 4496 B → 4084 B):
  - Özellik kaybettirmeyenler: ton tabloları asset'ten yığına (tek okuma, `tab_t`); liste (`h`) ve kilitler yığında, `g`'de pointer; kullanılmayan alanlar silindi; Start/End `commitEdit`'te sıralanıyor; satır 2'de "Carrier, no tone" → "Carrier".
  - Kullanıcı onayıyla: tuş panelinde 1 px boşluk yok (çerçeve var, sayfada 7 satır); menüde Skip/Lock yok (`3`/`9` var); DCS ters adı yok ("DCS code"); frekans girişi noktasız (`1455`).
  - Sonuç: **4084 B (12 B boş)** + 564 B asset.
- **Host testleri** (`cssscan/test/run.sh`): `decode` (tablolar asset `.bin`'den, `tables.h`), `list` (frekanslı kayıtlar, beklenen çıktıyla karşılaştırma), **`scan`** (varsayılan aralık, kHz girişi, ters sıra, bant reddi, adım ve başa dönme, kilit atlama). Hepsi 0 hata. `alias` testi CSS Scan'den çıkarıldı.
- README yazıldı: kullanım, ekran, tuşlar, menü, sınırlar (RF yolu, 40 ms/adım, SQL > 0, CSS Finder'dan çıkarılanlar).

**Doğrulanmadı (cihaz)**
- Taramanın gerçekten frekans değiştirdiği (REG_38/39 + REG_30) ve 40 ms beklemede squelch'in güvenilir okunduğu.
- `draw_frequency` görünümü, sinyalde durma ve 2 s sonra devam, VFO'ya frekans + ton yazılması.

## 2026-12-07 — CSS Finder tarama planı Faz 1: okunur tuş paneli

Plan commit'lenip push'landı (`b4aadc73`). Faz 1 commit'lenmedi.
- **Asset altyapısı:** `cssfinder/gen_assets.py` oluşturuldu. `build.sh` 4 adımlı oldu (assets → compile → objcopy → pack `--assets`). Panel metinleri `table(..., stride=)` ile üretiliyor; sığmayan metin derlemeyi durduruyor, böylece NUL sorunu derleme anında yakalanıyor.
- **Panel:**
  - Normal (7 px) font, sayfa başına 7 satır.
  - Tuş adı x 0–39 arasında ortalanmış. İlk denemede firmware'in `UI_PrintStringSmallNormalInverse` stiliyle ters (içi dolu) kapsül vardı. Kullanıcı isteğiyle önce **sadece çerçeve** oldu (8 px satırda, bit 7 kenar). Ardından "1 px padding olsun" istendi. Yazı API'si yalnızca 8 px satırlara bastığı için her satır önce son fb satırına (scratch, line 6) basılıyor, yığındaki bir tampona kopyalanıyor ve hücre üstü + 2 px konumuna kaydırılarak OR'lanıyor (APRS RX'in kaydırma yöntemi). Hücre 10 px: kenar, 1 px boşluk, 7 px yazı, 1 px boşluk; alt kenar sonraki hücrenin üstüyle ortak. Hücreler `draw_rect` ile çiziliyor (içi boş). Bu nedenle sayfa başına 5 tuş sığıyor; 7 tuş = 2 sayfa (`KEYS 1/2`). Kod 2872 → **2992 B**.
  - Kullanıcı: "güzel". Ek istek: başka sayfa olduğunu gösteren yukarı/aşağı ok. Sağ kenarda FoxHunt / APRS işaretleri (5×3 px) eklendi: ▲ sağ üstte (y=1, önceki sayfa varsa), ▼ sağ altta (y=51, sonraki sayfa varsa). Açıklama metinleri 12 → **11 karakter** (x 44–120). Okla çakışmama ve okun iki satıra bölünmemesi `_Static_assert` ile kontrol ediliyor. Kod **3084 B**, asset 126 B.
  - Açıklama x=44'ten başlıyor, en fazla 12 karakter.
  - Sayfa bilgisi durum çubuğunda başlığın yerinde (`KEYS 1/1`).
  - Panelde UP/DOWN ve F sayfa değiştiriyor, diğer tuşlar kapatıyor.
- Host testleri: `run.sh` asset başlığını Docker içinde `/tmp`'ye üretiyor ve `-I/tmp` ile derliyor; repo'ya dosya yazılmıyor.
- Boyut: kod 2816 → **2872 B**, asset 133 B. Uyarı yok, testler temiz.

**Doğrulanmadı**
- (Kullanıcı cihazda doğruladı: "çalışıyor".)

## 2026-12-07 — CSS Finder tarama modu: soru-cevap ve plan

Kullanıcı: iki frekans arasında app'te verilen adımlarla tarama, sinyal gelenin tonunu çözme; `F` panelinin okunaklı olması. Yalnızca inceleme ve plan yapıldı: [CSS_FINDER_SCAN_PLAN.md](CSS_FINDER_SCAN_PLAN.md).
- İnceleme: overlay API'de frekans değiştiren bir servis yok. Spectrum3D bunu REG_38/39 + REG_30 ile yapıyor ve aralığı VFO'nun RF yolu tarafında (280 MHz sınırı, 630–840 MHz boşluğu) tutuyor. CSS Finder da aynı kısıta uyacak.
- Kararlar:
  - Aralık tuşla girilecek (kHz rakamları).
  - Adımlar 5 / 6.25 / 10 / 12.5 / 25 kHz.
  - Sinyalde durup bitince devam edilecek.
  - Atla + oturum boyunca kilitle; `0` mini menü, `3` atla, `9` kilitle.
  - VFO'ya frekans + ton yazılacak.
  - Panel büyük fontlu ve sayfalı olacak; metinler İngilizce.
- Boyut riski: ~1.35 KB ek iş ve 1280 B boş alan var. Önlem olarak metinler asset alanına taşınacak.

## 2026-12-07 — CSS Finder ikiye ayrıldı: CSS Finder RL

Kullanıcı: "bu sürümü CSSFinderRL olarak çevirelim, sonra röle kısmını uygulamadan çıkartalım ve CSS Finder'ı oradan devam ettirelim." Commit'lenmedi.
- **CSS Finder RL** (`App/apps/cssfinderrl/`):
  - `c872655d` sürümünün kopyası (`git show HEAD:`): kaynak, `app.ld`, `build.sh`, README ve testler.
  - `APP_NAME "CSS Finder RL"` (13 karakter, menüye tam sığıyor), dosya `CSSFinderRL.app`.
  - Ekran başlığı `CSS FIND RL` (11 karakter, x=46'da bitiyor, "YCE" x=48'de). `CSS FINDER RL` YCE ile çakışırdı.
  - Testlerin `include`'u ve `run.sh` yolu güncellendi. README'nin başında CSS Finder'a yönlendirme var.
  - **3732 B**, testler temiz.
- **CSS Finder** (yalnızca alım):
  - Kaldırılanlar: `testTx`, `txSubAudio`, `stepTest`, `testTone`; TX register sabitleri; `PTT`/`3`/`4`/`6` tuşları; mikrofon tercihi; TX ekranı; alt satırdaki test tonu bilgisi; RPT/OFFSET/DENIED/NOTONE mesajları.
  - Config yine 2 bayt (magic, hoparlör).
  - `F` paneli 7 satır oldu; "F this key map" satırı eklendi.
  - Kalanlar: REG_37 düzeltmesi, arka ışık, hoparlör ikonu, `F:KEYS`.
  - README'den röle bölümleri ve yayın uyarısı çıkarıldı; yerine RL'ye yönlendirme eklendi.
  - **3732 → 2816 B** (1280 B boş). Uyarı yok, testler temiz.
- İki app ayrı slotlarda çalışıyor ve ayarları ayrı (config slot başına tutuluyor). Yan yana kurulabiliyorlar.

**Cihaz testi (kullanıcı):** "çalışıyor": iki app yan yana kurulu ve çalışıyor. Commit'lenip push'landı.

**Doğrulanmadı**
- RL'deki röle tetik testinin kontrol listesi (TODO).

## 2026-12-07 — CSS Finder: tuş haritası paneli

Kullanıcı: arayüze, tuş haritasını açan tuşun yazdığı bir kısım. Commit'lenmedi.
- **`F`** tuş haritası panelini açıyor: tam ekran, 9 satır 3x5 font, `HELP[][27]`. Panel açıkken **herhangi bir tuş sadece paneli kapatıyor**; panel açıkken PTT yayın başlatmıyor. Tespit arka planda devam ediyor.
- Ana ekranda ilk liste satırının sağında (x=104) **`F:KEYS`** ipucu var; yayın sırasında gizleniyor. Liste boşken gösterilen iki satırlık tuş hatırlatması "No tones yet" oldu.
- `HELP` satırları en fazla 25 karakter, dizi genişliği 27. Tam dolan bir dizgi NUL'unu uyarısız kaybedeceği için bir bayt pay bırakıldı. İlk taslakta bir satır 28 karakterdi; derlemeden önce düzeltildi.
- Boyut **3452 → 3732 B** (364 B boş). Uyarı yok.

**Cihaz testi (kullanıcı):** "çalışıyor": panel ve `F` tuşu K1 mini'de çalışıyor.

Commit'lenip push'landı. Bu commit'te şunlar da var: REG_37 düzeltmesi, sinyalde arka ışık, hoparlör ikonu, röle tetik testi. Röle tetik testinin kontrol listesi ayrıca doğrulanmadığı için TODO'da açık kaldı.

## 2026-12-07 — CSS Finder: röle tetik testi

Kullanıcı: arka ışık ve hoparlör ikonu "çok iyi çalışıyor". Yeni istek: röle erişim tonunu PTT ile deneme. Bu ilk kez yayın yapan özellik. Commit'lenmedi.
- **İnceleme (`radio.c`, `driver/bk4829.c`):**
  - `tx_set_params` = `RADIO_SetTxParametersEx(true)`. VFO'nun TX frekansı, PA ve **en sonda VFO'nun kendi TX alt sesi** yazılıyor.
  - `BK4819_PrepareTransmit` → `TxOn_Beep`: REG_30 = 0xC1FE, yani **mikrofon ADC'si açık** (bit 2) ve sesli kimlik verilebiliyor.
  - BK4829'da TX alt sesi: CTCSS REG_51 = 0x9040, REG_07 = round(ton×206488/100000); DCS REG_51 = 0xA033, REG_07 = 2775, REG_08 = Golay kelimesinin düşük ve yüksek 12 biti.
- **Soru-cevap kararları:**
  - Röle açılırsa sadece gösterilecek.
  - Ofset yoksa (TX = RX) yayın **engellenecek**.
  - Yayın en fazla **10 s** sürecek.
  - Test tonu: listede seçili ton ya da `4`/`6` ile 50 CTCSS arasında elle seçilen ton. Otomatik sırayla deneme **önerilmedi** (kimliksiz kısa yayınlar röleyi meşgul eder); kullanıcı elle seçimi seçti.
  - Mikrofon `3` tuşuyla açılıp kapanacak ve **kaydedilecek**. Varsayılan açık.
- **Uygulama:**
  - `testTx()`: önce kontroller (test tonu var mı, `tx_freq != rx_freq`, `tx_state() == 0`). Ardından `tx_set_params` → `txSubAudio()` (VFO'nun alt sesinin üzerine test tonu yazılıyor) → mikrofon kapalıysa REG_30 bit 2 temizleniyor. PTT bırakılana ya da 10 s dolana kadar bekleniyor. Sonra `tx_end` → `rearm()`.
  - Bırakıldıktan sonra 150–800 ms arasında squelch açılırsa (rölenin kuyruğu) `RPT OPEN <ton>`, açılmazsa `No reply <ton>`. Sonra `prevKey = PTT`; basılı kalan PTT yeniden tetiklemiyor.
  - VFO'ya yazılmıyor.
  - Ekran: yayın sırasında büyük `TX 88.5 Hz` ve altında `MIC ON/OFF - release`. Alt satırda `-87dBm TX88.5 MIC` ve frekans. Liste boşken iki satırlık tuş hatırlatması.
  - Mesaj tablosu `MSG_TXT[][18]`. İlk yazımda genişlik 17 verilmişti: `"NO OFFSET - no TX"` 17 karakter olduğu için NUL'suz kalacaktı; derlemeden önce düzeltildi.
  - Config 3 bayt oldu (magic, hoparlör, mikrofon kapalı). Eski 2 baytlık config'te mikrofon açık kalıyor.
- Boyut **2504 → 3452 B** (644 B boş). Uyarı yok, host testleri temiz.
- README: yayın uyarısı (kimlik bildir, röleyi meşgul etme), "Repeater trigger test" bölümü, mesaj tablosu, yanlış pozitif/negatif sınırlamaları.

**Doğrulanmadı (cihaz)**
- Test tonunun gerçekten yayında olduğu (ikinci bir alıcıda CSS Finder ile kontrol edilebilir).
- Mikrofon kapalıyken tonun yine gittiği (REG_30 bit 2 yalnızca mikrofonu kesmeli).
- Röle kuyruğu tespiti, 10 s sınırı, `NO OFFSET` engeli, `tx_end` sonrası CSS taramasının devam ettiği.

## 2026-12-07 — CSS Finder: alıcı sağır kalıyordu (BK4829 REG_37)

CSS Finder v0.1 commit'lenip push'lanmıştı (`d56e5e0d`). Bu düzeltme commit'lenmedi.
- **Cihaz testi (kullanıcı):** Tonlu simplex yayında hiçbir şey algılanmadı. Sol alttaki RSSI −170 dBm civarında takılı kaldı.
- **Teşhis:** −170 dBm = RSSI register'ı 0 (−160 + band düzeltmesi), yani app açıldıktan sonra alıcı zinciri çalışmıyordu. App, alıcıyı yeniden kurarken `driver/bk4819.c`'den kopyalanmış `RX_TurnOn` sabitlerini yazıyordu: REG_37 = 0x1F0F, REG_30 = 0xBFF1. Ama K1 / K5 v3 **BK4829** kullanıyor ve firmware **`driver/bk4829.c`** ile derleniyor (`App/CMakeLists.txt`). Orada REG_37 = **0x9F1F** (band gap, XTAL, DSP, LDO bypass). Yanlış değer alıcıyı sağır etti. REG_30, REG_51 ve CSS sonuç register'ları iki sürücüde aynı.
- **Düzeltme:** REG_37'ye artık hiç yazılmıyor. REG_30 app açılışında okunuyor (loader `RADIO_SetupRegisters` ile alıcıyı açmış oluyor) ve yeniden kurmada `0 → kaydedilen değer` yazılıyor (`spectrum.c` kalıbı). 0 okunursa yedek olarak 0xBFF1 kullanılıyor. Boyut **2456 B**, host testleri temiz.
- **Ders:** CLAUDE.md'ye ve OVERLAY_NOTLARI.md'ye eklendi: register değerleri için `bk4829.c`'ye bakılacak; mümkünse sabit yazmak yerine oku-sakla-geri yaz kalıbı kullanılacak.

**Cihaz testi (kullanıcı):** "güzel": düzeltmeden sonra alıcı ve ton tespiti çalışıyor.

**Kullanıcı istekleri (aynı gün):**
- Sinyal gelince arka ışık açılsın: squelch kapalıdan açığa geçtiğinde `backlight_on()` ve ekran yenileme. Işık normal süresi dolunca sönüyor.
- "SPK" yazısı yerine ikon: FoxHunt / APRS RX'in hoparlör ikonu (10 sütun) `status_line`'a x=64'ten kopyalanıyor. Pille çakışmadığı `_Static_assert` ile kontrol ediliyor.
- Boyut **2504 B** (+48). Uyarı yok.

**Doğrulanmadı**
- Arka ışığın sinyal gelince açılması ve hoparlör ikonunun cihazda nasıl göründüğü.

## 2026-12-07 — CSS Finder (CTCSS/DCS tespit) v0.1

Release dokümanları commit'lenip push'landı (`780462c0`). CSS Finder commit'lenmedi.
- **İnceleme:** Firmware'de bu iş zaten BK4819'un donanımsal CxCSS taraması ile yapılıyor (menüde R_CTCS/R_DCS taraması: `app/scanner.c`; tarayıcı: `app/chFrScanner.c`; sürücü: `driver/bk4819.c`). App aynı register dizisini `bk_write` ile kuruyor:
  - REG_51 = 0x0300 (`BK4819_SetScanFrequency`: TX tonu kapalı, otomatik CTCSS/CDCSS bant genişliği kapalı)
  - REG_37 = 0x1F0F ve REG_30 = 0 → 0xBFF1 (`BK4819_RX_TurnOn`)
  - Sonuç okuma: REG_69 bit 15 = 0 → 23 bitlik DCS kelimesi (REG_69/6A); REG_68 bit 15 = 0 → CTCSS frekans kelimesi, `× 4843 / 10000` (0.1 Hz). Okuma her sonuçtan sonra yeniden kurularak 200 ms'de bir yapılıyor (firmware 210 ms).
- **Kullanıcı kararları (soru-cevap):**
  - Özellikler: tespit, ölçülen Hz değeri, hoparlör, son tonlar listesi, VFO'ya yazma.
  - VFO'ya yazma iki tuşla: `MENU` RX+TX, `*` sadece TX (RX değişmiyor).
  - Ad **CSS Finder**, ekranda **"YCE"** etiketi, README ve kaynakta TA6YCE imzası.
- **Tasarım:**
  - Sonuçlar yalnızca squelch açıkken okunuyor. CTCSS iki ardışık eşit okumada kabul ediliyor (firmware gibi), ±5 Hz içindeki en yakın standart tona eşleniyor. DCS geçerli bir Golay kelimesi olmalı.
  - Liste 4 tonluk, en yeni başta. Ton canlıyken tekrar duyulursa sayaç artmıyor; 2 s söndükten sonra tekrar duyulursa artıyor.
  - Seçim en yeni tonu takip ediyor; UP/DOWN ile seçilen ton liste kaysa da seçili kalıyor (`pinned`).
  - VFO'ya yazma: `beam_get` → kod alanları değiştiriliyor → `vfo_stage` → app çıkıyor. API boyutu ve NULL kontrol ediliyor. Labs'ta BEAM köprüsü açık (`CMakePresets.json`); `vfotest` örneği hiçbir özel yetenek istemiyor.
  - Tablolar (CTCSS 50, DCS 104) kodun içinde; asset yok.
- **Host testleri** (`App/apps/cssfinder/test/run.sh`, Docker içindeki gcc, 64 bit olduğu için `_Static_assert` devre dışı):
  - 104 DCS kodu × 23 dönüş, firmware'in `DCS_GetCdcssCode` mantığıyla birebir; 0 hata.
  - **Öğrenilen:** 104 ters DCS kodunun **hepsi** havada başka bir normal kodla aynı bit dizisi (D023N = D047I, D025N = D244I, D754N = D116I). N ile I alıcıda ayırt edilemiyor. İlk taslaktaki "ters kod tespiti" dalı hiç çalışmayacaktı; kaldırıldı. Bunun yerine her normal kodun ters adı gösteriliyor (`DCS  = D047I`). Alias eşleşmesi 104 kodda iki yönde de doğru.
  - CTCSS en yakın ton eşleştirmesi 60.0–259.9 Hz aralığında firmware ile birebir. Frekans hesabı ilk taslakta `(x*31739)>>16` idi; 8192 değerin 42'sinde 0.1 Hz sapıyordu. Firmware'in bölme servisi (`uidivmod`) ile tam hesaba geçildi.
  - Liste ve seçim senaryosu (sahte `ticks_ms`): sayaç, sönme, seçim takibi, listeden düşme; beklendiği gibi.
- Derleme: **2452 B** (1644 B boş), uyarı yok.

**Doğrulanmadı**
- Cihazda hiçbir şey denenmedi: gerçek CTCSS/DCS tespiti, `meas` değerinin doğruluğu, ekran yerleşimi, `vfo_stage` ile VFO'ya yazma (RX+TX / sadece TX).
- Tarama modunda (REG_51 = 0x0300) squelch bitinin (REG_0C bit 1) normal çalıştığı.

## 2026-12-07 — APRS Link v0.1 release

Faz 4 ve imza commit'lenip push'landı (`3657b8d9`). Ardından kullanıcının isteğiyle GitHub Release oluşturuldu:
- **https://github.com/RedLighterr/uv-k1-k5v3-firmware-custom/releases/tag/aprslink-v0.1**
- Tag `aprslink-v0.1`, hedefi `3657b8d9` (doğrulandı). **Pre-release** olarak işaretli (v0.1 ve bilinen çift gönderim sorunu var). Düz `v0.1` yerine bu ad seçildi, çünkü fork upstream'in `v6.x`/`v7.x` firmware tag'lerini de taşıyor.
- Ek: `APRSLink-v0.1.zip` (15129 B). İçinde `3657b8d9`'dan temiz derlenmiş `APRSLink.app` 7916 B, `APRSLinkTX.app` 6433 B ve `APRSLinkEd.app` 7162 B var.
- **Öğrenilen:** GitHub release eklerinde `.app` uzantısına izin vermiyor ("name has a file extension that is not allowed"). İlk denemede gh yarım release'i kendisi geri aldı, geride ne tag ne release kaldı. Çözüm zip oldu; WORKFLOW'a not edildi. Tam SHA da gerekiyor: `--target` kısa SHA'yı kabul etmiyor.
- Release notu İngilizce. İçeriği: ne olduğu, üç dosya, firmware v6.3.0 şartı, önce profilin girilmesi (örnek konum uyarısı), SQL > 0, bilinen sorun, TX uyarısı, kılavuz bağlantısı (tag'e sabitlenmiş) ve atıf.

## 2026-12-07 — APRS Link Faz 4: README'ler

Faz 2/3 ve etiket işi commit'lenip push'landı (`7a3f1d9d`). Faz 4 commit'lenmedi.
- `App/apps/aprslink/README.md` ana kullanım kılavuzu oldu. İçeriği: üç app'in rolleri, neden üç app olduğu (4 KiB sınırı), ilk kullanım (profili önce gir), tuşlar, gönderim akışı ve sonuç metinleri tablosu, squelch şartı (SQL > 0), bilinen sorun (PTT basılı tutunca çift gönderim), orijinallerden farklar, derleme ve atıf/lisans (Apache-2.0, Armel F4HWN).
- `aprslinktx/README.md` ve `aprslinked/README.md` kısa tutuldu: ana README'ye yönlendiriyor, app'e özgü modları ve farkları anlatıyor.
- Dil İngilizce: upstream app README'leri İngilizce ve fork public.
- **İmza:** Kullanıcının isteğiyle çağrı işareti imza olarak eklendi. README'lerin atıf satırında "APRS Link modifications by TA6YCE, based on … by Armel F4HWN" yazıyor. Dört kaynak dosyanın fork notunda (`aprslink_app.c`, `aprslinktx_app.c`, `aprslinked_app.c`, `aprslink_profile.h`) "APRS Link changes: Copyright 2026 TA6YCE, Apache License 2.0" satırı var. armel'in telif notlarına dokunulmadı. Ekrandaki etiket çağrı işaretsiz kaldı ("YCE fix"): kullanıcı çağrı işaretinin ekranda kafa karıştırabileceğini söylemişti.
- README'deki önemli uyarı: paketle gelen profilde **örnek bir konum** (48°50.90'K 2°16.25'D, upstream varsayılanı) var. Kullanıcı ilk gönderimden önce kendi konumunu girmezse beacon o konumu bildirir.
- Sürüm 0.1'de bırakıldı (planda öyleydi).
- RX'in kör kaldığı süre README'de "tahmini 1–2 s, ölçülmedi" olarak yazıldı.

## 2026-12-07 — APRS Link: koruma geri alındı, "YCE fix" etiketi

- Kullanıcı: 200 ms bırakma koruması çift gönderimi **bitirmedi** ("hala var ama kalsın"). Bu yüzden hipotez (PTT kontağının titremesi + açılışta hâlâ basılı olan PTT) doğrulanmadı ya da tek sebep değil. Kullanıcının isteğiyle **koruma kaldırıldı**: `RELEASE_SLOTS`, `g.idle` ve ilgili kontroller silindi, Faz 2'deki davranışa dönüldü. Çift gönderim **bilinen ve kabul edilmiş sorun** olarak kaldı.
- Kullanıcı isteği: üç app'in arayüzüne bir ibare. "TA6YCE fix" önerildi, kullanıcı çağrı işaretinin insanların kafasını karıştırabileceğini söyleyip **"YCE"** istedi. "... fix" kalıbıyla **"YCE fix"** (7 karakter) seçildi; Link TX'teki 28 px'lik boşluğa tam sığıyor.
  - `aprslink_profile.h`: `APRS_LINK_BRAND "YCE fix"`, `APRS_LINK_BRAND_W` ve en fazla 7 karakter olduğunu kontrol eden `_Static_assert`.
  - APRS Link: alt satır, x=40, sonuç kapsülü yokken görünüyor (sonuç görünürken onun yerini alıyor).
  - APRS Link TX: durum çubuğu, x=40, y=1, gönderim sırasında görünmüyor (`TRANSMIT` kapsülü). F ikonuyla (x=70) çakışmadığı `_Static_assert` ile kontrol ediliyor.
  - APRS Link Ed: durum çubuğu, x=44, y=1, başlık (≤38) ile pil (≥83) arasında; çakışmama `_Static_assert` ile kontrol ediliyor.
- Boyutlar: Link **4020 B** (76 B boş), Link TX **3144 B**, Link Ed **3396 B**. Uyarı yok.

**Cihaz testi (kullanıcı, 2026-12-07):** "çalışıyor". Etiket üç app'te görünüyor; gönderim akışı çalışıyor.

## 2026-12-07 — APRS Link Faz 3 (cihaz testi): çift gönderim düzeltmesi (geri alındı, yukarıya bakın)

Kullanıcı Faz 2'yi cihazda denedi: "onun dışında çok iyi". Tek sorun: **APRS Link ana ekranında** PTT basılı tutulunca bazen iki kez gönderiyor. Basılı tutma süresi uzadıkça gönderim sayısı artıyor gibi; her seferinde olmuyor. TRANSMIT'in parmak PTT'deyken mi bırakınca mı başladığını kullanıcı net gözlemleyemedi.
- Kod incelemesi:
  - Loader TX'i başlatmadan önce PTT dahil tüm tuşların 100 ms bırakılmasını bekliyor (`APP_WaitKeyRelease`, `GPIO_IsPttPressed` = PB10, ana firmware ile aynı pin).
  - `get_key` sarmalayıcısında tuş tekrarı yok.
  - Koda göre tek basış tek gönderim olmalı.
- **Hipotez (kanıtlanmadı):** Uzun basışta PTT kontağı titriyor ve bir an ≥100 ms "bırakılmış" okunuyor. Loader'ın beklemesi bu yüzden yanlışlıkla geçiyor ve TX parmak hâlâ PTT'deyken gönderiyor. Link yeniden açıldığında `prevKey` 0'dan başladığı için hâlâ basılı olan PTT'yi yeni basış sayıyor; döngü basılı tutma süresince tekrar ediyor. Bu hipotez hem "süre arttıkça artıyor" hem de "her seferinde değil" gözlemiyle uyumlu.
- **Düzeltme:** `g.idle` sayacı eklendi; tuşsuz geçen key slotlarını sayıyor ve açılışta 0'dan başlıyor. MENU/PTT ancak öncesinde **≥ 4 slot (200 ms) hiç tuş yoksa** gönderim isteği oluşturuyor. Açılışta basılı olan ya da titreyen PTT artık istek oluşturamıyor. Bir yan etkisi var: başka bir tuştan sonra 200 ms içinde basılan PTT yok sayılıyor.
- Boyut: 3992 → **4024 B** (+32, 72 B boş). Uyarı yok.

**Doğrulanmadı**
- Düzeltmenin cihazda çift gönderimi gerçekten bitirdiği. Hipotez yanlışsa sorun sürer; o zaman TX ekranının parmak PTT'deyken mi başladığı gözlemlenmeli.
- Faz 3 listesinin geri kalanı ayrı ayrı raporlanmadı (meşgul kanalda bekleme, `TX DENIED`, RX'in kör kaldığı süre). Kullanıcının "çok iyi" geri bildirimi genel akışın çalıştığını gösteriyor.

## 2026-12-07 — APRS Link Faz 2: APRS Link'ten gönderim

Faz 1 commit'lenip push'landı (`4f07a2da`). Faz 2 commit'lenmedi.
- `aprslink_app.c`:
  - **MENU/PTT** gönderim isteği oluşturuyor (`g.res = RES_WAIT`, alt satırda `TX WAIT` kapsülü).
  - `listen()` her 50 ms'lik aralıkta `channel()` fonksiyonunu çağırıyor. Bu çağrı, meşguliyet yüzünden `house()` atlansa bile yapılıyor. Dilimleyici meşgulse ya da squelch açıksa (`REG_0C` bit 1) boş kalma süresi sıfırlanıyor. Kanal 100 + 0..127 ms boş kalınca `handoff("APRS Link TX", {LINK_CMD_SEND})` çağrılıyor ve app çıkıyor.
  - **EXIT** önce isteği iptal ediyor, ikinci EXIT çıkıyor.
  - **0** tuşu Link TX'in ayar ekranını açıyor.
  - Açılışta `handoff_read` ile sonuç okunuyor: `TX SENT`, `TX DENIED` ya da `NO CALLSIGN`, 5 s'lik ekran yenilemesine kadar görünüyor. Link TX yüklü değilse `NO LINK TX`.
- Plandan iki sapma (plana işlendi):
  - Kapsül durum çubuğunda değil **alt satırda** (x=40). Durum çubuğundaki `WAIT` "henüz paket yok" demek ve orada 4 karakterlik yer var.
  - SQL 0 için özel durum yok: squelch ayarını okuyan bir API olmadığı için SQL 0 ile "taşıyıcı var" durumu ayırt edilemiyor. **SQL > 0 gerekiyor** (DIGI ile aynı).
- Boyut: **3592 → 3992 B** (+400, 104 B boş; tahmin 200–300 B idi). Hiçbir özellik çıkarılmadı. Map dosyasından dağılım: `listen` +200, `draw` +76, giriş fonksiyonu +32, `RES_TXT` 72 B. Uyarı yok.
- Flash aşınması kontrol edildi: `cfg_save` karşılaştırma yapmıyor, ama `PY25Q16_WriteBuffer` (`py25q16.c:374`) yazmadan önce `memcmp` ile karşılaştırıp aynı içeriği yazmıyor. Link'in her gönderimde çıkması flash'ı aşındırmıyor. (Faz 1'de Link TX'e eklenen "gönder modunda kaydetme" önlemi bu yüzden gereksizmiş; zararı olmadığı için bırakıldı.)

**Doğrulanmadı**
- Cihazda uçtan uca gönderim, kanal bekleme, sonuç kapsülleri, RX'in kör kaldığı süre. Faz 3 listesi: [APRS_LINK_PLAN.md](APRS_LINK_PLAN.md) "Test planı".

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
