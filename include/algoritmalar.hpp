#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace banka {

template <typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& v, Kosul kosul) {
    std::vector<T> sonuc;
    for (const auto& x : v) {
        if (kosul(x)) sonuc.push_back(x);
    }
    return sonuc;
}

// Secmeli siralama
template <typename T, typename Once>
void sirala(std::vector<T>& v, Once once) {
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::size_t secilen = i;
        for (std::size_t j = i + 1; j < v.size(); ++j) {
            if (once(v[j], v[secilen])) secilen = j;
        }
        std::swap(v[i], v[secilen]);
    }
}

}  // namespace banka
