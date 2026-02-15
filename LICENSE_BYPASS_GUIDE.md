# 🔓 Lisans Bypass Rehberi - x64dbg

Bu rehber, lisans kontrol mekanizmalarını x64dbg ile nasıl analiz edip bypass edeceğinizi öğretir.

## 📚 Lisans Kontrol Programları

### 4-Kolay-LisansKontrolu.exe ⭐
**Zorluk:** Başlangıç
**Kontrol Tipi:** Basit tarih karşılaştırması
**Öğrenilecekler:**
- Time fonksiyonunu bulma
- Conditional jump'ları anlama
- Basit patching

### 5-Orta-TrialSuresi.exe ⭐⭐
**Zorluk:** Orta
**Kontrol Tipi:** Trial gün sayısı + Lisans dosyası kontrolü
**Öğrenilecekler:**
- Çoklu kontrol mekanizmaları
- Dosya okuma fonksiyonları
- String karşılaştırma bypass

### 6-Zor-GelismisLisans.exe ⭐⭐⭐
**Zorluk:** İleri
**Kontrol Tipi:** Hardware ID + Lisans anahtarı validasyonu + Trial
**Öğrenilecekler:**
- Karmaşık validation algoritmaları
- Hardware ID mekanizmaları
- Checksum hesaplamaları

---

## 🎯 Metod 1: Jump Patching (En Kolay)

### Adım 1: Kritik Noktayı Bul

1. **x64dbg'yi aç** ve programı yükle
2. **String search** yap (Sağ tık → Search for → All modules → String references)
3. Ara: `LICENSE EXPIRED` veya `TRIAL EXPIRED`
4. String'e çift tıkla, koda git

### Adım 2: Kontrol Jump'ını Bul

```assembly
; Tipik lisans kontrolü:
call check_license          ; Lisans kontrol fonksiyonu
test eax, eax              ; Return değerini kontrol et
je   short expired_label   ; Eğer 0 ise (expired) -> jump
; Lisans geçerli kodu burası
jmp  short continue
expired_label:
; Lisans dolmuş kodu burası
```

### Adım 3: Jump'ı Değiştir

**Seçenek A - Jump'ı Ters Çevir:**
- `je` (jump if equal) → `jne` (jump if not equal)
- `jz` (jump if zero) → `jnz` (jump if not zero)

**Seçenek B - NOP ile Doldur:**
- Jump instruction'ı seç
- Sağ tık → Binary → Fill with NOPs
- Jump devre dışı kalır

**Seçenek C - Direkt Jump:**
- Jump'ı geçerli kod bölümüne yönlendir
- `je expired` → `jmp valid`

### Adım 4: Patch'i Kaydet

1. Sağ tık → Patches → Patch file
2. Yeni exe olarak kaydet
3. Test et!

---

## 🎯 Metod 2: Return Value Manipulation

### check_license() Fonksiyonunu Bul

```assembly
; check_license fonksiyonu:
push rbp
mov rbp, rsp
...
; Lisans kontrolleri
...
mov eax, 0        ; Return 0 (expired)
pop rbp
ret
```

### Return Değerini Değiştir

**Yöntem:** `mov eax, 0` → `mov eax, 1`

1. Fonksiyonun sonunu bul
2. Return value'yu ayarlayan instruction'ı bul
3. Assemble et: `mov eax, 1`
4. Artık her zaman "geçerli" döner

---

## 🎯 Metod 3: Time Manipulation (Gelişmiş)

### time() Fonksiyonunu Hook'la

```assembly
; time() fonksiyonu çağrısı:
call [time]         ; Mevcut zamanı al
mov [rbp-8], rax    ; Kaydet
```

### Stratejiler:

**A) Breakpoint + Manuel Değer:**
1. `time()` çağrısına breakpoint koy
2. Fonksiyon döndükten sonra
3. RAX registerını manuel değiştir
4. Geçmişe veya geleceğe tarih yaz

**B) time() Return'ünü Patch:**
```assembly
; Orijinal:
call [time]

; Patch:
mov rax, 0x5FF00000  ; Sabit eski tarih
nop
nop
```

---

## 🎯 Metod 4: Conditional Breakpoint Kullanımı

### Dinamik Analiz

1. **Kritik noktaya breakpoint koy**
2. **Programı çalıştır** (F9)
3. **Breakpoint'te dur**
4. **Registerleri incele:**
   - EAX/RAX genellikle return value
   - Lisans kontrolü: 0 = expired, 1 = valid
5. **Değeri değiştir:**
   - RAX'e sağ tık → Modify
   - 0 → 1 yap
6. **Devam et** (F9)

---

## 📝 Program Bazlı Çözümler

### 🟢 4-Kolay-LisansKontrolu.exe

**Hedef:** `check_license()` fonksiyonunu bypass et

**Çözüm 1 - Jump Patch:**
```
1. String: "LICENSE EXPIRED" bul
2. Yukarı scroll, lisans kontrolünü bul
3. JE/JZ jump'ını JNE/JNZ yap
```

**Çözüm 2 - Return Value:**
```
1. check_license fonksiyonunu bul
2. "mov eax, 0" → "mov eax, 1"
3. Artık her zaman valid döner
```

**Çözüm 3 - Time Hook:**
```
1. time() çağrısına breakpoint
2. RAX'i eski bir tarihe set et (örn: 0x60000000)
3. Lisans hep geçerli olur
```

---

### 🟡 5-Orta-TrialSuresi.exe

**Hedef:** Trial ve lisans dosyası kontrollerini bypass et

**İki kontrol var:**
1. Lisans dosyası (`license.dat`)
2. Trial gün sayısı

**Strateji 1 - Lisans Dosyası Oluştur:**
```bash
echo PROD-12345 > license.dat
```

**Strateji 2 - Trial Kontrolünü Bypass:**
```
1. check_trial_days() fonksiyonunu bul
2. Return value'yu büyük bir sayı yap
3. Veya trial kontrol jump'ını devre dışı bırak
```

**Strateji 3 - Çoklu Patch:**
```
1. fopen() başarısız olsa bile devam et
2. strcmp() kontrolünü atlat
3. Trial hesaplamasını bypass et
```

---

### 🔴 6-Zor-GelismisLisans.exe

**Hedef:** Çok katmanlı lisans sistemini bypass et

**Kontroller:**
1. License key validation
2. Hardware ID matching
3. Trial period check

**Çözüm 1 - Ana Kontrol Bypass:**
```
1. check_license_status() fonksiyonunu bul
2. Struct üyelerini manuel set et:
   - is_licensed = 1
   - license_type = "Full"
```

**Çözüm 2 - Geçerli Key Üret:**
```
Hardware ID: DEADBEEF (program gösterir)
Format: XXXX-YYYY-BEEF-ZZZZ

1. İlk 4 hane ile checksum hesapla
2. Hardware ID'yi ekle (BEEF)
3. Örnek: 1234-5678-BEEF-9ABC
```

**Çözüm 3 - Validation Bypass:**
```
1. validate_license_key() fonksiyonunu bul
2. Tüm kontrolleri NOP'la
3. "mov eax, 1" ekle (return true)
4. ret
```

---

## 🛠️ x64dbg İpuçları

### String'leri Hızlıca Bulma
```
Ctrl + F → String references → "expired", "trial", "license"
```

### Fonksiyon Başlangıcını Bulma
```
- Kod içinde herhangi bir yerdeyken
- Yukarı scroll et
- "push rbp; mov rbp, rsp" pattern'ini ara
```

### Assembly Komutları
```
Seçili satırda:
- Space/Enter: Assemble (değiştir)
- Backspace: NOP ile doldur
- Ctrl + E: Binary edit
```

### Hızlı Patch
```
1. İstediğin değişiklikleri yap
2. Sağ tık → Patches
3. Patch file → Save
```

### Breakpoint Stratejileri
```
- F2: Toggle breakpoint
- Conditional BP: Sağ tık → Breakpoint → Condition
  Örnek: rax == 0 (sadece expired durumda dur)
```

---

## ⚠️ Yaygın Hatalar

### 1. Yanlış Jump Değiştirme
```
❌ JNE → JE (tersine çevirmek her zaman çalışmaz)
✅ Önce logic'i anla, sonra değiştir
```

### 2. Stack Bozma
```
❌ Fonksiyon ortasına JMP yapmak
✅ Stack balanced kalmalı (push/pop eşleşmeli)
```

### 3. NOPing çok Fazla
```
❌ Büyük kod bloklarını NOP'lamak
✅ Sadece gerekli instructionları NOP'la
```

---

## 🎓 Öğrenme Sırası

1. **4-Kolay-LisansKontrolu.exe** - Jump patching öğren
2. **5-Orta-TrialSuresi.exe** - Çoklu kontrolleri bypass et
3. **6-Zor-GelismisLisans.exe** - Karmaşık algoritmayı çöz

Her birinde farklı teknikleri deneyin:
- Jump patching
- Return value manipulation
- Time manipulation
- Register modification
- Keygen yazma (ileri seviye)

---

## 📹 Video İçin Konular

### Video 1 - Lisans Bypass Temelleri
- Jump patching nedir
- Conditional jumps (JE, JNE, JZ, JNZ)
- 4-Kolay-LisansKontrolu.exe bypass

### Video 2 - İleri Teknikler
- Return value manipulation
- Çoklu kontrol sistemleri
- 5-Orta-TrialSuresi.exe bypass

### Video 3 - Master Class
- Karmaşık validation algoritmaları
- Hardware ID kontrolü
- Keygen yazma
- 6-Zor-GelismisLisans.exe tam analiz

---

## 🔐 Etik Uyarı

Bu örnekler **sadece eğitim amaçlıdır**. Öğrendiklerinizi:
- ✅ Kendi yazdığınız programlarda
- ✅ İzin alınmış CTF yarışmalarında
- ✅ Güvenlik araştırmalarında
- ❌ Ticari yazılımları kırmak için **KULLANMAYIN**

Yazılım korsanlığı yasadışıdır ve etik değildir.
