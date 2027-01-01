#include "vadeli_hesap.hpp"

#include <sstream>
#include "hatalar.hpp"

namespace banka {

void VadeliHesap::aySonu(const Tarih& bugun) {
    const Para faiz = bakiye().yuzde(yillikFaiz_ / 12.0);
    if (faiz > Para(0)) islemYap(IslemTuru::Faiz, faiz, bugun);
}

void VadeliHesap::retBildir(const Tarih& bugun) const {
    if (bugun < vade_) {
        std::ostringstream os;
        os << no() << ": vade dolmadan çekim yapılamaz (vade " << vade_ << ").";
        throw VadeDolmadi(os.str());
    }
    Hesap::retBildir(bugun);
}

std::string VadeliHesap::ozet() const {
    std::ostringstream os;
    os << "[Vadeli] " << no() << "  bakiye " << bakiye() << "  (vade " << vade_
       << ", yıllık faiz %" << yillikFaiz_ << ")";
    return os.str();
}

}  // namespace banka
