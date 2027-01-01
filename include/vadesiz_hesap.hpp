#pragma once
#include "hesap.hpp"

namespace banka {

class VadesizHesap : public Hesap {
public:
    VadesizHesap(std::string no, Para ekLimit, Para ucret = Para(500))
        : Hesap(std::move(no)), ekLimit_(ekLimit), ucret_(ucret) {}
    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;

protected:
    bool cekilebilirMi(Para tutar, const Tarih&) const override {
        return tutar <= bakiye() + ekLimit_;
    }

private:
    Para ekLimit_;
    Para ucret_;
};

}  // namespace banka
