#include "kredi_karti_hesabi.hpp"

#include <sstream>

namespace banka {

void KrediKartiHesabi::aySonu(const Tarih& bugun) {
    const Para faiz = borc().yuzde(gecikmeFaizi_);
    if (faiz > Para(0)) islemYap(IslemTuru::Faiz, -faiz, bugun);
}

std::string KrediKartiHesabi::ozet() const {
    std::ostringstream os;
    os << "[Kredi Kartı] " << no() << "  bakiye " << bakiye() << "  (borç " << borc()
       << ", limit " << limit_ << ")";
    return os.str();
}

}  // namespace banka
