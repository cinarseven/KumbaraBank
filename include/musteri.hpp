#pragma once
#include <memory>
#include <string>
#include <vector>
#include "hesap.hpp"

namespace banka {

class Musteri {
public:
    Musteri(int no, std::string ad) : no_(no), ad_(std::move(ad)) {}
    int no() const { return no_; }
    const std::string& ad() const { return ad_; }
    bool sahipMi(const std::string& hesapNo) const;
    void hesapBagla(std::shared_ptr<Hesap> h);
    const std::vector<std::shared_ptr<Hesap>>& hesaplar() const { return hesaplar_; }

private:
    int no_;
    std::string ad_;
    std::vector<std::shared_ptr<Hesap>> hesaplar_;
};

}  // namespace banka
