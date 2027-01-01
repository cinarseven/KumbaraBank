#pragma once
#include <stdexcept>

namespace banka {

class BankaHatasi : public std::runtime_error {
    using std::runtime_error::runtime_error;
};
class YetersizBakiye : public BankaHatasi {
    using BankaHatasi::BankaHatasi;
};
class HesapBulunamadi : public BankaHatasi {
    using BankaHatasi::BankaHatasi;
};
class VadeDolmadi : public BankaHatasi {
    using BankaHatasi::BankaHatasi;
};
class GecersizIslem : public BankaHatasi {
    using BankaHatasi::BankaHatasi;
};

}  // namespace banka
