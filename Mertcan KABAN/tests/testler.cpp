#include <cassert>
#include <iostream>
#include <sstream>
#include <type_traits>

#include "banka.hpp"
#include "hatalar.hpp"

using namespace banka;

template <typename Hata, typename F>
bool firlatir(F f) {
    try {
        f();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

template <typename T>
std::string yazi(const T& x) {
    std::ostringstream os;
    os << x;
    return os.str();
}

static_assert(!std::is_copy_constructible_v<Hesap>);
static_assert(!std::is_copy_assignable_v<Hesap>);

void paraVeTarih() {
    assert(yazi(Para(1250)) == "12,50 TL");
    assert(yazi(Para(-5)) == "-0,05 TL");
    assert(Para(100000).yuzde(1.5) == Para(1500));
    assert(paraCozumle("12,5") == Para(1250));
    assert(!paraCozumle("-3") && !paraCozumle("abc") && !paraCozumle("1,234") && !paraCozumle(""));
    assert(yazi(Tarih{2026, 1, 5}) == "2026-01-05");
    assert((Tarih{2026, 11, 30}.sonrakiAySonu() == Tarih{2026, 12, 31}));
    assert((Tarih{2028, 1, 31}.sonrakiAySonu() == Tarih{2028, 2, 29}));
}

void carpmaVeOkuma() {
    assert(Para(1250) * 3 == Para(3750) && 3 * Para(5) == Para(15));
    Tarih t;
    std::istringstream iyi("2026 11 23"), kotu("2026 2 30");
    assert((iyi >> t && t == Tarih{2026, 11, 23}));
    assert(!(kotu >> t) && (t == Tarih{2026, 11, 23}));
}

void gunluk() {
    Kuyruk<int> k;
    assert(k.bosMu() && !(k.begin() != k.end()));
    k.ekle(1);
    k.cikar();
    k.ekle(2);
    assert(k.boyut() == 1 && *k.begin() == 2);
    SinirliGunluk<int> g(3);
    for (int i = 1; i <= 5; ++i) g.ekle(i);
    std::string s;
    for (int x : g) s += std::to_string(x);
    assert(s == "345");
}

void hesaplar() {
    Banka b;
    const int m = b.musteriEkle("Test");
    const auto vadesiz = b.vadesizAc(m, Para(100000));
    b.yatir(vadesiz, Para(20000));
    b.cek(vadesiz, Para(110000));
    assert(b.hesap(vadesiz).bakiye() == Para(-90000));
    assert(firlatir<YetersizBakiye>([&] { b.cek(vadesiz, Para(20000)); }));
    assert(firlatir<GecersizIslem>([&] { b.yatir(vadesiz, Para(0)); }));

    const auto vadeli = b.vadeliAc(m, Tarih{2027, 1, 31}, 12.0);
    b.yatir(vadeli, Para(100000));
    assert(firlatir<VadeDolmadi>([&] { b.cek(vadeli, Para(1)); }));

    const auto kart = b.krediKartiAc(m, Para(50000));
    b.cek(kart, Para(10000));
    assert(firlatir<YetersizBakiye>([&] { b.cek(kart, Para(40001)); }));

    assert(b.aySonuIslet() == 3);
    assert(b.hesap(vadesiz).bakiye() == Para(-90500));
    assert(b.hesap(vadeli).bakiye() == Para(101000));
    assert(b.hesap(kart).bakiye() == Para(-10300));
    b.aySonuIslet();  // 2027-01-31: vade doldu
    b.cek(vadeli, Para(1000));
}

void havaleVeOrtak() {
    Banka b;
    b.ornekVeriEkle();
    assert(b.hesap("TR0001").bakiye() == Para(125000));
    assert(b.sahipler("TR0001").size() == 2);
    assert(&b.musteri(1).hesaplar()[0]->gunluk() == &b.musteri(2).hesaplar()[0]->gunluk());

    const Para k = b.hesap("TR0001").bakiye(), h = b.hesap("TR0002").bakiye();
    assert(firlatir<YetersizBakiye>([&] { b.havale("TR0001", "TR0002", Para(99999999)); }));
    assert(firlatir<GecersizIslem>([&] { b.havale("TR0001", "TR0001", Para(1)); }));
    assert(firlatir<GecersizIslem>([&] { b.havale("TR0001", "TR0002", Para(-1)); }));
    assert(firlatir<HesapBulunamadi>([&] { b.havale("TR0001", "TR9999", Para(1)); }));
    assert(b.hesap("TR0001").bakiye() == k && b.hesap("TR0002").bakiye() == h);
    b.havale("TR0001", "TR0002", Para(5000));
    assert(b.hesap("TR0001").bakiye() == Para(120000));
    assert(b.hesap("TR0002").bakiye() == Para(1005000));

    assert(b.eksiBakiyeliler().size() == 1);
    assert(b.bakiyeyeGore().front()->no() == "TR0002");
    assert(b.toplamMevduat() == Para(1125000));
    assert(firlatir<GecersizIslem>([&] { b.ortakEkle("TR0001", 1); }));
    assert(firlatir<GecersizIslem>([&] { b.musteriEkle("  "); }));
}

int main() {
    paraVeTarih();
    carpmaVeOkuma();
    gunluk();
    hesaplar();
    havaleVeOrtak();
    std::cout << "Tum testler gecti\n";
}
