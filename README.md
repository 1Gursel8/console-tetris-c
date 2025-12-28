# C Konsol Tetris Oyunu

Bu proje, C programlama dili kullanılarak geliştirilmiş, komut satırı (terminal/konsol) üzerinde çalışan dinamik bir Tetris oyunudur. Proje, matris manipülasyonları, bellek yönetimi ve temel oyun algoritması mantığını sergilemek amacıyla hazırlanmıştır.

## 🚀 Özellikler

* **Dinamik Oyun Alanı:** Kullanıcı, oyun başlangıcında haritanın genişlik (taban) ve yükseklik (kenar) boyutlarını kendisi belirleyebilir.
* **Özgün Döndürme Mekanizması:** Bloklar, saat yönünde istenilen sayıda döndürülebilir.
* **Gelişmiş Skor Sistemi:** Tamamlanan satırlar otomatik olarak temizlenir ve puan, harita boyutuna göre dinamik olarak hesaplanır.
* **Yüksek Skor Takibi:** Oyun oturumu boyunca elde edilen en yüksek skor hafızada tutulur.
* **Rastgele Blok Üretimi:** 10 farklı blok varyasyonu rastgele olarak oluşturulur.

## 🛠 Kurulum ve Çalıştırma

Bu projeyi bilgisayarınızda çalıştırmak için **GCC** gibi bir C derleyicisine ihtiyacınız vardır.

1.  **Projeyi Klonlayın:**
    ```bash
    git clone https://github.com/1Gursel8/console-tetris-c.git
    cd console-tetris-c
    ```

2.  **Kodu Derleyin:**
    ```bash
    gcc main.c -o tetris
    ```

3.  **Oyunu Başlatın:**
    * Windows için:
        ```bash
        tetris.exe
        ```
    * Mac/Linux için:
        ```bash
        ./tetris
        ```

## 🎮 Nasıl Oynanır?

Oyun başlatıldığında menüden **"1. Tetris Oyna"** seçeneği seçilir ve boyutlar girilir. Oyun içi kontroller şu şekildedir:

### Kontrol Şeması
Oyun sırasında sistem sizden bir sayısal değer (input) bekler. Bu değer hem yerleştirme hem de döndürme için kullanılır:

| Girdi Tipi | Açıklama | Örnek |
| :--- | :--- | :--- |
| **Pozitif Sayı** | Bloğu belirtilen sütuna yerleştirir. | `3` (Bloğu 3. sütuna atar) |
| **Negatif Sayı** | Bloğu saat yönünde döndürür. | `-1` (1 kez döndür), `-2` (2 kez döndür) |
| **0 (Sıfır)** | Oyunu sonlandırır ve ana menüye döner. | `0` |

### Puanlama Mantığı
Puan formülü şu şekildedir:
`Puan = (Taban Genişliği * 100) / (Yükseklik - 1)`
Zorluk seviyesi (dar ve yüksek haritalar) arttıkça puan katsayısı değişebilir.

## 📸 Ekran Görüntüsü

### 1. Ana Menü
![Ana Menü](screenshots/menu.png)

### 2. Oyun Başlangıcı
![Başlangıç](screenshots/game_start.png)

### 3. Oynanış Görüntüleri
![Oynanış 1](screenshots/gaming1.png)
![Oynanış 2](screenshots/gaming2.png)

## 💻 Geliştirici

* **Gürsel Uyanık** - *Bilgisayar Mühendisliği Öğrencisi*
* GitHub: [github.com/1Gursel8]

---
*Bu proje eğitim amaçlı geliştirilmiştir.*