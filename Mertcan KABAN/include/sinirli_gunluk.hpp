#pragma once
#include "kuyruk.hpp"

namespace banka {

// En fazla 'kapasite' kayit tutar; dolunca en eskiyi atar (kompozisyon).
template <typename T>
class SinirliGunluk {
public:
    using const_iterator = typename Kuyruk<T>::const_iterator;
    explicit SinirliGunluk(std::size_t kapasite) : kapasite_(kapasite) {}
    void ekle(const T& kayit) {
        kuyruk_.ekle(kayit);
        if (kuyruk_.boyut() > kapasite_) kuyruk_.cikar();
    }
    std::size_t boyut() const { return kuyruk_.boyut(); }
    const_iterator begin() const { return kuyruk_.begin(); }
    const_iterator end() const { return kuyruk_.end(); }

private:
    Kuyruk<T> kuyruk_;
    std::size_t kapasite_;
};

}  // namespace banka
