#include "musteri.hpp"

#include "hatalar.hpp"

namespace banka {

bool Musteri::sahipMi(const std::string& hesapNo) const {
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) return true;
    }
    return false;
}

void Musteri::hesapBagla(std::shared_ptr<Hesap> h) {
    if (sahipMi(h->no())) throw GecersizIslem("Müşteri bu hesaba zaten bağlı.");
    hesaplar_.push_back(std::move(h));
}

}  // namespace banka
