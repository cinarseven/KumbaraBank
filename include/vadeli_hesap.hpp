#pragma once
#include "hesap.hpp"

namespace banka {

class VadeliHesap : public Hesap {
public:
    VadeliHesap(std::string no, Tarih vade, double yillikFaiz)
        : Hesap(std::move(no)), vade_(vade), yillikFaiz_(yillikFaiz) {}
    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;

protected:
    bool cekilebilirMi(Para tutar, const Tarih& bugun) const override {
        return bugun >= vade_ && tutar <= bakiye();
    }
    void retBildir(const Tarih& bugun) const override;

private:
    Tarih vade_;
    double yillikFaiz_;
};

}  // namespace banka
