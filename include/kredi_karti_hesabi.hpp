#pragma once
#include "hesap.hpp"

namespace banka {

// Borc, negatif bakiye olarak tutulur; para yatirmak borcu oder.
class KrediKartiHesabi : public Hesap {
public:
    KrediKartiHesabi(std::string no, Para limit, double gecikmeFaizi = 3.0)
        : Hesap(std::move(no)), limit_(limit), gecikmeFaizi_(gecikmeFaizi) {}
    Para borc() const { return bakiye() < Para(0) ? -bakiye() : Para(0); }
    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;

protected:
    bool cekilebilirMi(Para tutar, const Tarih&) const override {
        return tutar <= bakiye() + limit_;
    }

private:
    Para limit_;
    double gecikmeFaizi_;  // aylik yuzde
};

}  // namespace banka
