# EREN - Modern Harf Oyunu 🎮

Ultra modern iOS 18 tarzında tasarlanmış, hızlı refleks gerektiren bir harf tanıma oyunu!

## 🎯 Oyun Hakkında

EREN, ekranda rastgele görünen harflere hızlıca tepki vermeniz gereken eğlenceli bir oyundur. Hedef kelimedeki harfleri doğru bir şekilde tanıyarak puan kazanın!

## ✨ Özellikler

- 🎨 **iOS 18 Glassmorphism Tasarım**: Modern, şık ve profesyonel arayüz
- ⚡ **Hızlı Oynanış**: 60 saniye içinde maksimum puan hedefi
- 🎯 **60 Türkçe Kelime**: Farklı isimlerle her oyunda yeni deneyim
- 🏆 **Yüksek Skor Sistemi**: Kendi rekorunuzu kırmaya çalışın
- 💫 **Glow Efektleri**: Yumuşak ışıldamalar ve modern görsel efektler
- 📊 **Detaylı İstatistikler**: Doğruluk oranı ve performans takibi

## 🎮 Nasıl Oynanır?

1. **SPACE** tuşuna basarak oyunu başlatın
2. Ekranda rastgele bir harf belirir
3. Harf hedef kelimede **varsa** → **E** tuşuna basın
4. Harf hedef kelimede **yoksa** → **N** tuşuna basın
5. Her doğru cevap **+10 puan**, her yanlış veya zaman aşımı **-5 puan**
6. 60 saniye içinde en yüksek skoru elde etmeye çalışın!

## 🛠️ Kurulum

### Gereksinimler

- macOS (veya Linux/Windows SDL2 ile)
- SDL2 kütüphanesi
- SDL2_ttf kütüphanesi
- GCC derleyici

### SDL2 Kurulumu (macOS)

```bash
brew install sdl2 sdl2_ttf
```

### Derleme ve Çalıştırma

```bash
gcc -o eren_game eren_game.c $(sdl2-config --cflags --libs) -lSDL2_ttf
./eren_game
```

## 🎨 Tasarım Özellikleri

- **Glassmorphism**: Yarı saydam kartlar ve yumuşak blur efektleri
- **Rounded Corners**: 20px yarıçaplı modern köşeler
- **Gradient Backgrounds**: Ultra yumuşak renk geçişleri (RGB 8-28)
- **Glow Effects**: Çok katmanlı ışıldama efektleri
- **Mini Buttons**: iOS tarzı mini glassmorphic butonlar
- **Responsive Layout**: 1000x700px modern grid düzeni

## 📊 Performans Rozetleri

- 🏆 **200+ puan**: EFSANE!
- ⚡ **150+ puan**: MÜKEMMEL!
- ✨ **100+ puan**: HARIKA!
- 💫 **50+ puan**: GÜZEL!

## 🎯 Kelime Havuzu

Oyun 60 farklı Türkçe isimle oynanabilir:
- EREN, ALI, AYSE, MEHMET, FATMA, AHMET, ZEYNEP...
- Her oyunda rastgele bir kelime seçilir

## 📁 Dosya Yapısı

```
ereninc/
├── eren_game.c              # Ana oyun kodu
├── eren_game                # Derlenmiş executable
├── eren_game_highscore.txt  # Yüksek skor kaydı
└── README.md                # Bu dosya
```

## 🎮 Kontroller

| Tuş | Fonksiyon |
|-----|-----------|
| `SPACE` | Oyunu başlat |
| `E` | Harf kelimedeki VAR |
| `N` | Harf kelimede YOK |
| `ESC` | Çıkış |

## 🏆 Yüksek Skor

Yüksek skorunuz otomatik olarak `eren_game_highscore.txt` dosyasına kaydedilir ve her oyunda görüntülenir.

## 💡 İpuçları

- Harfler 0.7 saniyede bir değişir, hızlı olun!
- Cevap vermezseniz de -5 puan kaybedersiniz
- Doğruluk oranınızı %80'in üzerinde tutmaya çalışın
- 200+ puan için neredeyse mükemmel olmanız gerekir!

## 🎨 Teknik Detaylar

- **Dil**: C
- **Grafik**: SDL2
- **Font**: SDL2_ttf (Helvetica)
- **FPS**: ~60
- **Çözünürlük**: 1000x700px

## 📝 Lisans

Bu proje kişisel kullanım için geliştirilmiştir.

## 👨‍💻 Geliştirici

Yusuf Kara

---

**Keyifli Oyunlar! 🎮✨**
