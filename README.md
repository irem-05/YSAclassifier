# YSA Sınıflandırıcı – Yapay Sinir Ağı Uygulaması

C++, Qt 6 ve SQLite kullanılarak geliştirilmiş, iki boyutlu düzlem üzerinde yapay sinir ağı ile sınıflandırma işlemi gerçekleştiren masaüstü uygulaması.

Uygulama, kullanıcıların koordinat düzlemine farklı sınıflara ait veri noktaları eklemesine, yapay sinir ağını eğitmesine ve modelin oluşturduğu karar sınırını görsel olarak incelemesine olanak tanır.

## Özellikler

- **Etkileşimli Veri Görselleştirme:** Koordinat düzlemine fare tıklamalarıyla veri noktaları ekleme.
- **İkili Sınıflandırma:** Verileri iki farklı sınıfa ayırma.
- **Yapay Sinir Ağı:** Sigmoid aktivasyon fonksiyonuna sahip tek nöronlu modelin Delta Kuralı ile eğitilmesi.
- **Karar Sınırı Görselleştirme:** Eğitim sonucunda oluşan sınıflandırma sınırını grafik üzerinde gösterme.
- **Eğitim Metrikleri:** Eğitim sürecini aşağıdaki değerlerle takip etme:
  - Epoch (Dönem)
  - Loss (Kayıp)
  - Accuracy (Doğruluk)
  - Ağırlıklar (w1, w2)
  - Bias (Önyargı)
- **SQLite Veritabanı:** Veri noktalarını veritabanında saklama.
- **Temizleme İşlevi:** Eklenen noktaları ve veri kümesini temizleme.

## Kullanılan Teknolojiler

| Teknoloji | Kullanım Amacı |
|---|---|
| C++ | Uygulama geliştirme ve algoritma |
| Qt 6 Widgets | Grafiksel kullanıcı arayüzü |
| Qt Graphics View | İki boyutlu düzlem ve görselleştirme |
| SQLite | Veri saklama |
| CMake | Proje derleme ve yapılandırma |
| MinGW | C++ derleyicisi |

## Uygulamanın Çalışma Mantığı

1. Kullanıcı, Class 1 veya Class 2 sınıflarından birini seçer.
2. Koordinat düzlemine tıklayarak seçilen sınıfa ait veri noktalarını ekler.
3. TRAIN butonuna basarak yapay sinir ağı eğitimini başlatır.
4. Model, Delta Kuralı kullanarak ağırlıklarını ve bias değerini günceller.
5. Eğitim tamamlandığında kayıp, doğruluk ve diğer eğitim metrikleri görüntülenir.
6. Modelin oluşturduğu karar sınırı koordinat düzleminde çizilir.

## Proje Dosya Yapısı

```text
YSAclassifier/
│
├── main.cpp
├── mainwindow.cpp
├── mainwindow.h
├── mainwindow.ui
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Gereksinimler

- C++ derleyicisi
- Qt 6
- CMake
- MinGW (Windows ortamında derleme için)

## Kurulum ve Çalıştırma

Öncelikle projeyi bilgisayarınıza klonlayın:

```bash
git clone https://github.com/irem-05/YSAclassifier.git
cd YSAclassifier
```

Projeyi yapılandırın:

```bash
cmake -S . -B build
```

Projeyi derleyin:

```bash
cmake --build build
```

Windows ortamında uygulamayı çalıştırın:

```powershell
.\build\YSAclassifier.exe
```

Uygulamanın çalışabilmesi için Qt çalışma zamanı kütüphanelerinin sistem PATH değişkeninde bulunması gerekir.

