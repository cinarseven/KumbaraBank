#pragma once
#include <ostream>
#include <string>
#include "islem.hpp"
#include "sinirli_gunluk.hpp"

namespace banka {

class Hesap {
public:
    explicit Hesap(std::string no) : no_(std::move(no)) {}
    Hesap(const Hesap&) = delete;
    Hesap& operator=(const Hesap&) = delete;
    virtual ~Hesap() = default;

    void paraYatir(Para tutar, const Tarih& bugun);
    void paraCek(Para tutar, const Tarih& bugun);  // sanal degil: ortak akis

    virtual void aySonu(const Tarih& bugun) = 0;
    virtual std::string ozet() const = 0;

    const std::string& no() const { return no_; }
    Para bakiye() const { return bakiye_; }
    const SinirliGunluk<Islem>& gunluk() const { return gunluk_; }

protected:
    virtual bool cekilebilirMi(Para tutar, const Tarih&) const { return tutar <= bakiye_; }
    virtual void retBildir(const Tarih&) const;
    void islemYap(IslemTuru tur, Para fark, const Tarih& tarih);

private:
    std::string no_;
    Para bakiye_;
    SinirliGunluk<Islem> gunluk_{10};
};

std::ostream& operator<<(std::ostream& os, const Hesap& h);

}  // namespace banka
