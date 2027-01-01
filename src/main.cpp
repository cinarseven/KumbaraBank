#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "banka.hpp"
#include "hatalar.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace banka;

namespace {

std::string sor(const std::string& istem) {
    std::cout << istem;
    std::string satir;
    if (!std::getline(std::cin, satir)) std::exit(0);
    if (!satir.empty() && satir.back() == '\r') satir.pop_back();
    return satir;
}

template <typename T>
T sayiSor(const std::string& istem) {
    while (true) {
        std::istringstream akis(sor(istem));
        T deger{};
        char fazla;
        if (akis >> deger && !(akis >> fazla)) return deger;
        std::cout << "Geçersiz sayı.\n";
    }
}

Para paraSor(const std::string& istem) {
    while (true) {
        if (auto p = paraCozumle(sor(istem))) return *p;
        std::cout << "Geçersiz tutar (örnek: 500 ya da 12,50).\n";
    }
}

void hesapAc(Banka& b) {
    const int m = sayiSor<int>("Müşteri no: ");
    const int tur = sayiSor<int>("Tür (1 Vadesiz, 2 Vadeli, 3 Kredi Kartı): ");
    std::string no;
    if (tur == 1) {
        no = b.vadesizAc(m, paraSor("Ek hesap limiti (TL): "));
    } else if (tur == 2) {
        Tarih vade;
        vade.yil = sayiSor<int>("Vade yılı: ");
        vade.ay = sayiSor<int>("Vade ayı: ");
        vade.gun = sayiSor<int>("Vade günü: ");
        no = b.vadeliAc(m, vade, sayiSor<double>("Yıllık faiz (%): "));
    } else if (tur == 3) {
        no = b.krediKartiAc(m, paraSor("Kart limiti (TL): "));
    } else {
        throw GecersizIslem("Geçersiz hesap türü.");
    }
    std::cout << "Hesap açıldı: " << no << '\n';
}

void ozetGoster(const Banka& b) {
    const Hesap& h = b.hesap(sor("Hesap no: "));
    std::cout << h << "\nSahipler:";
    for (const auto& ad : b.sahipler(h.no())) std::cout << " [" << ad << ']';
    std::cout << "\nSon işlemler (eskiden yeniye):\n";
    for (const auto& i : h.gunluk()) std::cout << "  " << i << '\n';
}

void raporlar(const Banka& b) {
    std::cout << "Toplam mevduat: " << b.toplamMevduat() << "\nEksi bakiyeli hesaplar:\n";
    for (const Hesap* h : b.eksiBakiyeliler()) std::cout << "  " << *h << '\n';
    std::cout << "Bakiyeye göre (büyükten küçüğe):\n";
    for (const Hesap* h : b.bakiyeyeGore()) std::cout << "  " << *h << '\n';
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Banka b;
    while (true) {
        std::cout << "\n====== KumbaraBank ====== (tarih: " << b.bugun() << ")\n"
                  << "1) Müşteri ekle  2) Hesap aç  3) Ortak ekle\n"
                  << "4) Para yatır    5) Para çek  6) Havale\n"
                  << "7) Hesap özeti   8) Ay sonunu işlet\n"
                  << "9) Örnek veri yükle  10) Raporlar  0) Çıkış\n";
        const int secim = sayiSor<int>("Seçiminiz: ");
        try {
            switch (secim) {
                case 0: return 0;
                case 1: {
                    const int no = b.musteriEkle(sor("Ad soyad: "));
                    std::cout << "Müşteri no: " << no << '\n';
                    break;
                }
                case 2: hesapAc(b); break;
                case 3: {
                    const std::string no = sor("Hesap no: ");
                    b.ortakEkle(no, sayiSor<int>("Müşteri no: "));
                    std::cout << "Ortak eklendi.\n";
                    break;
                }
                case 4:
                case 5: {
                    const std::string no = sor("Hesap no: ");
                    const Para tutar = paraSor("Tutar (TL): ");
                    if (secim == 4) b.yatir(no, tutar);
                    else b.cek(no, tutar);
                    std::cout << "Yeni bakiye: " << b.hesap(no).bakiye() << '\n';
                    break;
                }
                case 6: {
                    const std::string k = sor("Kaynak hesap: ");
                    const std::string h = sor("Hedef hesap: ");
                    b.havale(k, h, paraSor("Tutar (TL): "));
                    std::cout << "Havale yapıldı.\n";
                    break;
                }
                case 7: ozetGoster(b); break;
                case 8: {
                    const auto adet = b.aySonuIslet();
                    std::cout << "Ay sonu işlendi (yeni tarih " << b.bugun() << "): " << adet
                              << " hesap güncellendi.\n";
                    break;
                }
                case 9:
                    b.ornekVeriEkle();
                    std::cout << "Örnek veri yüklendi (TR0001-TR0003).\n";
                    break;
                case 10: raporlar(b); break;
                default: std::cout << "Geçersiz seçim.\n";
            }
        } catch (const BankaHatasi& e) {
            std::cout << "Hata: " << e.what() << '\n';
        }
    }
}
