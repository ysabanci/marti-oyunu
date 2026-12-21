# Martı Firarda

C ve [raylib](https://www.raylib.com/) ile yazdığımız, Flappy Bird mantığında bir martı oyunu. Pamukkale Üniversitesi Bilgisayar Mühendisliği 1. sınıf Algoritmalar ve Programlama dersi için yaptık.

**Yazanlar:** [Yiğit Sabancı](https://github.com/ysabanci), [Özgür Ekizoğlu](https://github.com/ozgurekizoglu)

![Oynanış](docs/oynanis.gif)

## Oyun

Martının 10 canı var. Amaç kartallara çarpmadan simitleri toplayıp en yüksek skoru yapmak. Kartala veya tavana çarpınca 1 can gidiyor, aşağı düşünce oyun direkt bitiyor. Her simit 10 puan.

Gizemli kutudan şunlardan biri çıkıyor:

| Zar | Ne oluyor |
| --- | --- |
| 1 | Ekrandaki kartallar temizleniyor |
| 2 | 10 saniye boyunca 2 kat puan |
| 3-6 | 20 saniyeliğine Şeytani veya İlahi moda geçiliyor |

- **Şeytani mod:** oyun hızlanıyor, kartallar çoğalıyor, simitler azalıyor.
- **İlahi mod:** yerçekimi azalıyor, simitler çoğalıyor, kartallar azalıyor.

## Kontroller

| Tuş | İşlev |
| --- | --- |
| `SPACE` | Zıpla |
| `P` | Durdur / devam et |
| `F` | Tam ekran |
| `R` | Oyun bitince tekrar başla |
| `ESC` | Çıkış |

## Derleme ve çalıştırma

raylib ve CMake (3.24 veya üstü) kurulu olmalı. macOS için:

```sh
brew install raylib cmake
```

1. `main.c` içindeki `DOSYA_YOLU` satırına `raylibdokusu` klasörünün kendi bilgisayarındaki yolunu yaz. Yol `/` ile başlayıp `/` ile bitmeli:

   ```c
   #define DOSYA_YOLU "/Users/kullaniciadi/Desktop/marti-oyunu/raylibdokusu/"
   ```

2. Derle ve çalıştır:

   ```sh
   cmake -B build
   cmake --build build
   ./build/oyun
   ```

## Müzikler

Müzikler telif nedeniyle repoda yok, oyun onlar olmadan da çalışıyor. Kendi müziğini eklemek istersen `raylibdokusu` klasörüne şu isimlerle koyabilirsin:

- `normal.ogg`: normal mod
- `d1.ogg`, `d2.ogg`, `d3.ogg`: Şeytani mod
- `h1.ogg`, `h2.ogg`, `h3.ogg`: İlahi mod

## Kodla ilgili notlar

**Skor tablosu:** En yüksek 10 skor `highscores.txt` dosyasında tutuluyor. Her satırda önce isim, sonra boşluk, sonra skor var. Yeni skor eklenince liste bubble sort ile büyükten küçüğe sıralanıyor.

**Pointer kullanımı:**

- **Dosya işlemleri:** `FILE *` dosyada nerede kaldığımızı takip ediyor. Böylece `fscanf` her döngüde baştan değil, kaldığı yerden okuyor.
- **Karakter dizileri:** `const char* isim` ile bütün diziyi kopyalamak yerine metnin bellekte başladığı adresi gönderiyoruz. `const` da fonksiyonun ismi değiştirmesini engelliyor.
- **Yapıyı ve değişkeni güncelleme:** `OyunuSifirla` fonksiyonu adres alıyor, böylece `main` içindeki değişkenleri doğrudan değiştirebiliyor. Yapının elemanlarına `o->can = 10;` şeklinde erişiyoruz.

## Görev paylaşımı

Önce birlikte oyunun hikayesini düşünüp hangi özellikleri ekleyeceğimizi planladık, sonra basit çizimlerle oyunun iskeletini kurduk. Oyun oynanabilir hale gelince birimiz müzik ve ses efektlerine, birimiz görsellere yoğunlaştı. En sonda genel düzenlemeleri birlikte yaptık.
