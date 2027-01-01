#include "banka.hpp"

#include "algoritmalar.hpp"
#include "hatalar.hpp"
#include "kredi_karti_hesabi.hpp"
#include "vadeli_hesap.hpp"
#include "vadesiz_hesap.hpp"

namespace banka {

int Banka::musteriEkle(const std::string& ad) {
    if (ad.find_first_not_of(" \t") == std::string::npos) throw GecersizIslem("Ad boş olamaz.");
    const int no = static_cast<int>(musteriler_.size()) + 1;
    musteriler_.push_back(std::make_unique<Musteri>(no, ad));
    return no;
}

Musteri& Banka::musteriBul(int no) {
    for (const auto& m : musteriler_) {
        if (m->no() == no) return *m;
    }
    throw GecersizIslem("Müşteri bulunamadı.");
}

const Musteri& Banka::musteri(int no) const {
    for (const auto& m : musteriler_) {
        if (m->no() == no) return *m;
    }
    throw GecersizIslem("Müşteri bulunamadı.");
}

Hesap& Banka::bul(const std::string& no) {
    for (const auto& h : hesaplar_) {
        if (h->no() == no) return *h;
    }
    throw HesapBulunamadi("Hesap bulunamadı: " + no);
}

const Hesap& Banka::hesap(const std::string& no) const {
    for (const auto& h : hesaplar_) {
        if (h->no() == no) return *h;
    }
    throw HesapBulunamadi("Hesap bulunamadı: " + no);
}

std::string Banka::yeniNo() const {
    std::string sayi = std::to_string(hesaplar_.size() + 1);
    while (sayi.size() < 4) sayi.insert(0, "0");
    return "TR" + sayi;
}

std::string Banka::kaydet(int musteriNo, std::shared_ptr<Hesap> h) {
    Musteri& m = musteriBul(musteriNo);
    hesaplar_.push_back(h);
    m.hesapBagla(h);
    return h->no();
}

std::string Banka::vadesizAc(int musteriNo, Para ekLimit) {
    if (ekLimit < Para(0)) throw GecersizIslem("Limit eksi olamaz.");
    return kaydet(musteriNo, std::make_shared<VadesizHesap>(yeniNo(), ekLimit));
}

std::string Banka::vadeliAc(int musteriNo, Tarih vade, double yillikFaiz) {
    if (!vade.gecerliMi() || vade <= bugun_) throw GecersizIslem("Vade ileri bir tarih olmalı.");
    if (!(yillikFaiz >= 0 && yillikFaiz <= 100)) throw GecersizIslem("Faiz 0-100 arasında olmalı.");
    return kaydet(musteriNo, std::make_shared<VadeliHesap>(yeniNo(), vade, yillikFaiz));
}

std::string Banka::krediKartiAc(int musteriNo, Para limit) {
    if (limit <= Para(0)) throw GecersizIslem("Kart limiti sıfırdan büyük olmalı.");
    return kaydet(musteriNo, std::make_shared<KrediKartiHesabi>(yeniNo(), limit));
}

void Banka::ortakEkle(const std::string& hesapNo, int musteriNo) {
    Musteri& m = musteriBul(musteriNo);
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            m.hesapBagla(h);
            return;
        }
    }
    throw HesapBulunamadi("Hesap bulunamadı: " + hesapNo);
}

void Banka::yatir(const std::string& hesapNo, Para tutar) { bul(hesapNo).paraYatir(tutar, bugun_); }

void Banka::cek(const std::string& hesapNo, Para tutar) { bul(hesapNo).paraCek(tutar, bugun_); }

void Banka::havale(const std::string& kaynak, const std::string& hedef, Para tutar) {
    Hesap& k = bul(kaynak);
    Hesap& h = bul(hedef);
    if (&k == &h) throw GecersizIslem("Aynı hesaba havale yapılamaz.");
    k.paraCek(tutar, bugun_);  // reddedilirse hicbir sey degismez
    h.paraYatir(tutar, bugun_);
}

std::size_t Banka::aySonuIslet() {
    bugun_ = bugun_.sonrakiAySonu();
    for (const auto& h : hesaplar_) h->aySonu(bugun_);
    return hesaplar_.size();
}

void Banka::ornekVeriEkle() {
    if (!musteriler_.empty()) throw GecersizIslem("Örnek veri yalnız boş bankaya yüklenir.");
    const int ayse = musteriEkle("Ayşe Yılmaz");
    const int mehmet = musteriEkle("Mehmet Kaya");
    const std::string ortak = vadesizAc(ayse, Para(100000));
    ortakEkle(ortak, mehmet);
    bul(ortak).paraYatir(Para(200000), Tarih{2026, 11, 2});
    bul(ortak).paraCek(Para(75000), Tarih{2026, 11, 17});
    yatir(vadeliAc(ayse, Tarih{2027, 5, 1}, 36.0), Para(1000000));
    cek(krediKartiAc(mehmet, Para(500000)), Para(120000));
}

std::vector<std::string> Banka::sahipler(const std::string& hesapNo) const {
    std::vector<std::string> adlar;
    for (const auto& m : musteriler_) {
        if (m->sahipMi(hesapNo)) adlar.push_back(m->ad());
    }
    return adlar;
}

std::vector<const Hesap*> Banka::tumHesaplar() const {
    std::vector<const Hesap*> v;
    for (const auto& h : hesaplar_) v.push_back(h.get());
    return v;
}

std::vector<const Hesap*> Banka::eksiBakiyeliler() const {
    return filtrele(tumHesaplar(), [](const Hesap* h) { return h->bakiye() < Para(0); });
}

std::vector<const Hesap*> Banka::bakiyeyeGore() const {
    auto v = tumHesaplar();
    sirala(v, [](const Hesap* a, const Hesap* b) { return a->bakiye() > b->bakiye(); });
    return v;
}

Para Banka::toplamMevduat() const {
    Para toplam;
    for (const auto& h : hesaplar_) {
        if (h->bakiye() > Para(0)) toplam += h->bakiye();
    }
    return toplam;
}

}  // namespace banka
