#pragma once
#include <compare>
#include <istream>
#include <ostream>

namespace banka {

struct Tarih {
    int yil = 2026;  // sira onemli: <=> yil, ay, gun sirasiyla karsilastirir
    int ay = 1;
    int gun = 1;
    auto operator<=>(const Tarih&) const = default;
    bool gecerliMi() const;
    Tarih sonrakiAySonu() const;
};

std::ostream& operator<<(std::ostream& os, const Tarih& t);

// "2026 11 23" bicimini okur; gecersiz tarihte akis hata durumuna gecer.
std::istream& operator>>(std::istream& is, Tarih& t);

}  // namespace banka
