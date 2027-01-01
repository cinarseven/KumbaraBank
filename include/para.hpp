#pragma once
#include <compare>
#include <optional>
#include <ostream>
#include <string>

namespace banka {

// Tutar kurus cinsinden tamsayi olarak tutulur.
class Para {
public:
    explicit Para(long long kurus = 0) : kurus_(kurus) {}
    long long kurus() const { return kurus_; }
    Para operator+(const Para& s) const { return Para(kurus_ + s.kurus_); }
    Para operator-(const Para& s) const { return Para(kurus_ - s.kurus_); }
    Para operator-() const { return Para(-kurus_); }
    Para operator*(int adet) const { return Para(kurus_ * adet); }
    Para& operator+=(const Para& s) { kurus_ += s.kurus_; return *this; }
    Para yuzde(double oran) const;  // 1.5 = %1,5
    auto operator<=>(const Para&) const = default;

private:
    long long kurus_;
};

inline Para operator*(int adet, const Para& p) { return p * adet; }

std::ostream& operator<<(std::ostream& os, const Para& p);

// "12", "12,5" ya da "12.50" bicimini okur; gecersizse bos doner.
std::optional<Para> paraCozumle(const std::string& metin);

}  // namespace banka
