# KumbaraBank — Banka Hesap Simülatörü

BILB2001 Yazılım Geliştirme I, 2026–2027 Güz, Proje 3 (C++20).

**Ekip:** Mertcan KABAN (453702), Çınar SEVEN (453757)

## Derleme, çalıştırma, test
macOS / Linux:

    cmake -S . -B build
    cmake --build build
    ./build/uygulama
    ctest --test-dir build --output-on-failure

Windows (Visual Studio):

    cmake -S . -B build
    cmake --build build
    build\Debug\uygulama.exe
    ctest --test-dir build -C Debug --output-on-failure

CLion: klasörü açın, `uygulama` ya da `testler` hedefini seçip çalıştırın.

## Örnek veri
Menüde `9`: Ayşe Yılmaz, Mehmet Kaya; TR0001 ortak vadesiz, TR0002 vadeli, TR0003 kredi kartı.

## Ek puan
- E2: istisna sınıfları ve güçlü garanti
- E5: kendi `filtrele` / `sirala` şablonlarıyla raporlar

Akış: derleme ve testler → `9` → `7` (TR0001) → `5` (TR0002, vade reddi) → `6` havale → `8` ay sonu → `10` raporlar.
