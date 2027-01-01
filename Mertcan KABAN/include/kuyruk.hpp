#pragma once
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace banka {

// Tek bagli FIFO kuyruk: arkaya ekler, onden cikarir.
template <typename T>
class Kuyruk {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* d) : dugum_(d) {}
        const T& operator*() const { return dugum_->deger; }
        const_iterator& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const const_iterator& d) const { return dugum_ != d.dugum_; }

    private:
        const Dugum* dugum_;
    };

    Kuyruk() = default;
    Kuyruk(const Kuyruk&) = delete;
    Kuyruk& operator=(const Kuyruk&) = delete;
    ~Kuyruk() {
        while (!bosMu()) cikar();  // uzun zincirde ozyinelemeli yikimi onler
    }

    void ekle(const T& deger) {
        std::unique_ptr<Dugum> yeni(new Dugum{deger, nullptr});
        Dugum* ham = yeni.get();
        if (son_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) throw std::out_of_range("Kuyruk bos");
        bas_ = std::move(bas_->sonraki);
        if (!bas_) son_ = nullptr;
        --boyut_;
    }

    bool bosMu() const { return boyut_ == 0; }
    std::size_t boyut() const { return boyut_; }
    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;  // gozlemci
    std::size_t boyut_ = 0;
};

}  // namespace banka
