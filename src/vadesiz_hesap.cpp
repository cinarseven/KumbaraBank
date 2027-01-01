#include "vadesiz_hesap.hpp"

#include <sstream>

namespace banka {

void VadesizHesap::aySonu(const Tarih& bugun) {
    islemYap(IslemTuru::Ucret, -ucret_, bugun);
}

std::string VadesizHesap::ozet() const {
    std::ostringstream os;
    os << "[Vadesiz] " << no() << "  bakiye " << bakiye() << "  (ek hesap limiti " << ekLimit_ << ")";
    return os.str();
}

}  // namespace banka
