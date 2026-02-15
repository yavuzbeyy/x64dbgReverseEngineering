# x64dbg Reverse Engineering Örnekleri

Bu klasörde x64dbg ile reverse engineering pratiği yapmak için 6 farklı crackme programı bulunmaktadır.

## Programlar

### 1. 1-Kolay-StringKarsilastirma.exe
- **Zorluk:** ⭐ Başlangıç seviyesi
- **Hedef:** Doğru şifreyi bul
- **Öğrenilecekler:**
  - x64dbg'de program açma
  - Breakpoint koyma
  - String'leri bulma
  - strcmp fonksiyonunu analiz etme

**İpucu:** String'lere bak, şifre bellekte plain text olarak tutuluyor.

### 2. 2-Orta-XORSifreleme.exe
- **Zorluk:** ⭐⭐ Orta seviye
- **Hedef:** XOR ile şifrelenmiş password'ü bul
- **Öğrenilecekler:**
  - XOR şifreleme nasıl çalışır
  - Memory dump alma
  - XOR key'ini bulma
  - Şifrelenmiş veriyi decode etme

**İpucu:** XOR anahtarı 0x42. Şifreli veriyi bul ve decode et.

### 3. 3-Zor-SerialKeyValidation.exe
- **Zorluk:** ⭐⭐⭐ İleri seviye
- **Hedef:** Geçerli bir serial key üret veya validasyon algoritmasını bypass et
- **Öğrenilecekler:**
  - Serial key validation algoritması analizi
  - Jump patching (JMP/JNZ değiştirme)
  - Algoritma reverse engineering
  - Keygen yazma

**İpucu:** Serial formatı XXXX-YYYY-ZZZZ. Validation fonksiyonunu incele.

### 4. 4-Kolay-LisansKontrolu.exe
- **Zorluk:** ⭐ Başlangıç seviyesi
- **Hedef:** Süresi dolmuş lisansı bypass et
- **Öğrenilecekler:**
  - Time-based kontrolleri anlama
  - Conditional jump'ları değiştirme
  - Basit lisans bypass teknikleri

**İpucu:** Lisans tarihi geçmişte. Jump'ları tersine çevir veya time() fonksiyonunu manipüle et.

### 5. 5-Orta-TrialSuresi.exe
- **Zorluk:** ⭐⭐ Orta seviye
- **Hedef:** 30 günlük trial süresini bypass et veya lisans dosyası oluştur
- **Öğrenilecekler:**
  - Çoklu kontrol mekanizmalarını bypass etme
  - Dosya okuma operasyonlarını anlama
  - Trial period hesaplamalarını manipüle etme

**İpucu:** İki yol var - lisans dosyası oluştur (PROD-XXXXX) veya trial kontrolünü bypass et.

### 6. 6-Zor-GelismisLisans.exe
- **Zorluk:** ⭐⭐⭐ İleri seviye
- **Hedef:** Hardware ID tabanlı lisans sistemini crack et
- **Öğrenilecekler:**
  - Karmaşık validation algoritmaları
  - Hardware fingerprinting
  - Çok katmanlı lisans kontrolü bypass
  - Keygen algoritması geliştirme

**İpucu:** Hardware ID: DEADBEEF. License format: XXXX-YYYY-BEEF-ZZZZ. Validation algoritmasını reverse et.

## Derleme

Programları derlemek için:
```bash
compile.bat
```

veya manuel olarak:
```bash
gcc -o "1-Kolay-StringKarsilastirma.exe" crackme_easy.c -m64
gcc -o "2-Orta-XORSifreleme.exe" crackme_medium.c -m64
gcc -o "3-Zor-SerialKeyValidation.exe" crackme_hard.c -m64
gcc -o "4-Kolay-LisansKontrolu.exe" crackme_license_easy.c -m64
gcc -o "5-Orta-TrialSuresi.exe" crackme_license_medium.c -m64
gcc -o "6-Zor-GelismisLisans.exe" crackme_license_hard.c -m64
```

## x64dbg ile Analiz Adımları

### Temel Kullanım
1. x64dbg'yi aç
2. File -> Open -> İlgili .exe dosyasını seç
3. Program entry point'te durur

### Önemli Kısayollar
- **F2:** Breakpoint koy/kaldır
- **F7:** Step Into (fonksiyonun içine gir)
- **F8:** Step Over (fonksiyonu atla)
- **F9:** Run (çalıştır)
- **Ctrl+G:** Belirli bir adrese git
- **Ctrl+F:** String/byte ara

### String'leri Bulma
1. Sağ tık -> Search for -> All modules -> String references
2. İlgili string'i bul (örn: "Access Granted")
3. String'e çift tıkla, kodu göster
4. Orada breakpoint koy

### Memory İnceleme
1. Dump sekmesine git
2. İlgili adresi bul
3. HEX ve ASCII görünümünü incele

### Jump Patching (Bypass)
1. Kritik karşılaştırma yerini bul (JE, JNE, JNZ vs.)
2. Sağ tık -> Assemble
3. Jump'ı değiştir (örn: JNE -> JE)
4. File -> Patch File -> Patch edilen dosyayı kaydet

## Çözümler

### Easy Level Çözümü
- Şifre: `Secret123`
- Metod: String references'tan direkt görülebilir

### Medium Level Çözümü
- Şifre: `Hacker`
- Metod: XOR encrypted array'i bul, 0x42 ile XOR'la

### Hard Level Çözümü
Geçerli bir serial: `3645-5463-2026`
- İlk 4 hane toplamı 18 olmalı (3+6+4+5=18)
- İkinci 4 hane, ilk 4 hanenin tersi (5463)
- Son 4 hane: 2026

**Alternatif:** Validation check'i bypass et (JNZ -> JMP)

## Dikkat

Bu programlar sadece eğitim amaçlıdır. Öğrendiklerinizi yalnızca yasal ve etik amaçlar için kullanın.

## Videolar İçin Konular

1. **Video 1 - Giriş:** x64dbg kurulumu, arayüz tanıtımı, crackme_easy analizi
2. **Video 2 - Orta Seviye:** XOR şifreleme, memory dump, crackme_medium çözümü
3. **Video 3 - İleri Seviye:** Serial validation analizi, patching, keygen yazma
"# x64dbgReverseEngineering" 
"# x64dbgReverseEngineering" 
