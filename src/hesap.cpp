#include "hesap.hpp"

#include "hatalar.hpp"

namespace banka {

void Hesap::paraYatir(Para tutar, const Tarih& bugun) {
    if (tutar <= Para(0)) throw GecersizIslem("Tutar sıfırdan büyük olmalı.");
    islemYap(IslemTuru::Yatirma, tutar, bugun);
}

void Hesap::paraCek(Para tutar, const Tarih& bugun) {
    if (tutar <= Para(0)) throw GecersizIslem("Tutar sıfırdan büyük olmalı.");
    if (!cekilebilirMi(tutar, bugun)) retBildir(bugun);
    else islemYap(IslemTuru::Cekme, -tutar, bugun);
}

void Hesap::retBildir(const Tarih&) const {
    throw YetersizBakiye(no_ + ": yetersiz bakiye ya da limit.");
}

void Hesap::islemYap(IslemTuru tur, Para fark, const Tarih& tarih) {
    const Para yeni = bakiye_ + fark;
    const Para tutar = fark < Para(0) ? -fark : fark;
    gunluk_.ekle(Islem{tur, tutar, yeni, tarih});  // hata olursa bakiye degismez
    bakiye_ = yeni;
}

std::ostream& operator<<(std::ostream& os, const Hesap& h) {
    return os << h.ozet();
}

}  // namespace banka
