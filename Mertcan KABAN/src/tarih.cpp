#include "tarih.hpp"

namespace banka {
namespace {
int gunSayisi(int yil, int ay) {
    if (ay == 2) {
        const bool artik = (yil % 4 == 0 && yil % 100 != 0) || yil % 400 == 0;
        return artik ? 29 : 28;
    }
    return (ay == 4 || ay == 6 || ay == 9 || ay == 11) ? 30 : 31;
}
}  // namespace

bool Tarih::gecerliMi() const {
    return yil >= 1900 && yil <= 2200 && ay >= 1 && ay <= 12 && gun >= 1 &&
           gun <= gunSayisi(yil, ay);
}

Tarih Tarih::sonrakiAySonu() const {
    const int y = ay == 12 ? yil + 1 : yil;
    const int a = ay == 12 ? 1 : ay + 1;
    return Tarih{y, a, gunSayisi(y, a)};
}

std::ostream& operator<<(std::ostream& os, const Tarih& t) {
    os << t.yil << (t.ay < 10 ? "-0" : "-") << t.ay << (t.gun < 10 ? "-0" : "-") << t.gun;
    return os;
}

std::istream& operator>>(std::istream& is, Tarih& t) {
    Tarih yeni;
    if (is >> yeni.yil >> yeni.ay >> yeni.gun) {
        if (yeni.gecerliMi()) t = yeni;
        else is.setstate(std::ios::failbit);
    }
    return is;
}

}  // namespace banka
