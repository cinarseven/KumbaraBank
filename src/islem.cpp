#include "islem.hpp"

namespace banka {

std::ostream& operator<<(std::ostream& os, const Islem& i) {
    const char* ad = "";
    switch (i.tur) {
        case IslemTuru::Yatirma: ad = "YATIRMA"; break;
        case IslemTuru::Cekme:   ad = "ÇEKME";   break;
        case IslemTuru::Ucret:   ad = "ÜCRET";   break;
        case IslemTuru::Faiz:    ad = "FAİZ";    break;
    }
    return os << i.tarih << "  " << ad << "  " << i.tutar << "  bakiye " << i.sonrakiBakiye;
}

}  // namespace banka
