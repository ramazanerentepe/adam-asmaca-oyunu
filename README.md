# Adam Asmaca Oyunu

> **Görsel Programlama dersi – 3. Ödev** kapsamında geliştirilmiştir.

Qt (C++) ile yazılmış, kelimelerini SQLite veritabanından alan bir adam asmaca oyunu. Kelimeleri uygulama içinden ekleyip düzenleyebilir, ardından rastgele seçilen kelimeyi harf harf tahmin ederek adam asılmadan bulmaya çalışırsınız.

| | |
|---|---|
| **Ders** | Görsel Programlama |
| **Ödev** | Ödev 3 |
| **Geliştirici** | Ramazan Eren Tepe |
| **Dil / Çatı** | C++17, Qt 6 Widgets, Qt SQL (SQLite) |
| **Derleme** | CMake, Qt Creator (Qt 6.12.0, MinGW 64-bit) |

## Oyun Kuralları ve Özellikler

- Sol paneldeki tablodan kelimeler **eklenir, değiştirilir ve silinir**; değişiklikler `kelimeler.db` dosyasına kaydedilir.
- **BAŞLA** ile veritabanından **rastgele** bir kelime seçilir ve harf sayısı kadar `_` gösterilir.
- Doğru tahmin edilen harf, kelimede geçtiği **bütün yerlerde** açılır.
- Yanlış harf listeye eklenir ve adamın **bir parçası daha** çizilir; aynı yanlış harf tekrar girilirse ceza verilmez.
- **Büyük/küçük harf ayrımı yoktur** ve Türkçe kuralları geçerlidir (`I`–`ı`, `İ`–`i`).
- Bütün harfler bulunduğunda oyun kazanılır; **10. yanlışta** oyun biter ve kelime gösterilir.
- Arayüz ve çizim, pencere boyutuyla **orantılı** olarak büyüyüp küçülür.

## Proje Yapısı

```
├── CMakeLists.txt     # CMake derleme yapılandırması
├── main.cpp           # Uygulamanın giriş noktası
├── mainwindow.h/.cpp  # Ana pencere: panellerin yerleşimi
├── mainwindow.ui      # Qt Designer arayüz dosyası
├── kelimepaneli.h/.cpp  # Sol panel: kelime tablosu, ekleme/değiştirme/silme
├── oyunpaneli.h/.cpp  # Sağ panel: tahmin, yanlış harfler ve oyun mantığı
├── adamcizimi.h/.cpp  # Adam asmaca çizimi (10 parça)
├── veritabani.h/.cpp  # SQLite bağlantısı ve sorgular
├── kelimeler.db       # Kelimelerin tutulduğu veritabanı
└── images/            # Çizim parçaları ve resimler.qrc
```

## Derleme ve Çalıştırma

### Depoyu klonlama
```bash
git clone https://github.com/ramazanerentepe/adam-asmaca-oyunu.git
cd adam-asmaca-oyunu
```

### Qt Creator ile
1. [Qt 6](https://www.qt.io/download) ve Qt Creator'ı kurun.
2. Qt Creator'da **File → Open File or Project** ile `CMakeLists.txt` dosyasını açın.
3. Bir kit seçin (ör. *Desktop Qt 6.x MinGW 64-bit*) ve **Run** (Ctrl+R) ile çalıştırın.

### Komut satırı ile
```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="<Qt kurulum yolu>/6.x/mingw_64"
cmake --build build
```

## Hazır Sürüm (Windows)

Qt kurmadan çalıştırmak için derlenmiş sürüm, deponun [**Releases**](https://github.com/ramazanerentepe/adam-asmaca-oyunu/releases) bölümünden zip olarak indirilebilir. Zip'i açıp `AdamAsmacaOyunu.exe` dosyasını çalıştırmanız yeterlidir. `kelimeler.db` dosyası exe ile aynı klasörde kalmalıdır.

> [!WARNING]
> Uygulama dijital olarak imzalanmadığı için Windows SmartScreen ilk açılışta
> **"Windows bilgisayarınızı korudu"** uyarısı gösterebilir. Bu, imzasız uygulamalar
> için normaldir. Çalıştırmak için **Ek bilgi → Yine de çalıştır** seçeneğine tıklayın.

## Lisans

Bu proje [Apache License 2.0](LICENSE) ile lisanslanmıştır.
