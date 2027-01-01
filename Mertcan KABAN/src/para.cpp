#include "para.hpp"

#include <cctype>
#include <cmath>

namespace banka {

Para Para::yuzde(double oran) const {
    return Para(std::llround(static_cast<double>(kurus_) * oran / 100.0));
}

std::ostream& operator<<(std::ostream& os, const Para& p) {
    long long k = p.kurus();
    if (k < 0) {
        os << '-';
        k = -k;
    }
    os << k / 100 << ',' << (k % 100 < 10 ? "0" : "") << k % 100 << " TL";
    return os;
}

std::optional<Para> paraCozumle(const std::string& metin) {
    long long lira = 0, kurus = 0;
    int liraHane = 0, kurusHane = 0;
    bool ayrac = false;
    for (char c : metin) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            if (ayrac) {
                if (++kurusHane > 2) return std::nullopt;
                kurus = kurus * 10 + (c - '0');
            } else {
                if (++liraHane > 12) return std::nullopt;
                lira = lira * 10 + (c - '0');
            }
        } else if ((c == ',' || c == '.') && !ayrac) {
            ayrac = true;
        } else {
            return std::nullopt;
        }
    }
    if (liraHane == 0 || (ayrac && kurusHane == 0)) return std::nullopt;
    if (kurusHane == 1) kurus *= 10;
    return Para(lira * 100 + kurus);
}

}  // namespace banka
