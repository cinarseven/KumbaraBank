#pragma once
#include <ostream>
#include "para.hpp"
#include "tarih.hpp"

namespace banka {

enum class IslemTuru { Yatirma, Cekme, Ucret, Faiz };

struct Islem {
    IslemTuru tur;
    Para tutar;
    Para sonrakiBakiye;
    Tarih tarih;
};

std::ostream& operator<<(std::ostream& os, const Islem& i);

}  // namespace banka
