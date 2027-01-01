#pragma once
#include <memory>
#include <string>
#include <vector>
#include "musteri.hpp"

namespace banka {

class Banka {
public:
    int musteriEkle(const std::string& ad);
    std::string vadesizAc(int musteriNo, Para ekLimit);
    std::string vadeliAc(int musteriNo, Tarih vade, double yillikFaiz);
    std::string krediKartiAc(int musteriNo, Para limit);
    void ortakEkle(const std::string& hesapNo, int musteriNo);

    void yatir(const std::string& hesapNo, Para tutar);
    void cek(const std::string& hesapNo, Para tutar);
    void havale(const std::string& kaynak, const std::string& hedef, Para tutar);
    std::size_t aySonuIslet();
    void ornekVeriEkle();

    const Hesap& hesap(const std::string& no) const;
    const Musteri& musteri(int no) const;
    std::vector<std::string> sahipler(const std::string& hesapNo) const;
    const Tarih& bugun() const { return bugun_; }

    // Raporlar
    std::vector<const Hesap*> eksiBakiyeliler() const;
    std::vector<const Hesap*> bakiyeyeGore() const;
    Para toplamMevduat() const;

private:
    Hesap& bul(const std::string& no);
    Musteri& musteriBul(int no);
    std::string yeniNo() const;
    std::string kaydet(int musteriNo, std::shared_ptr<Hesap> h);
    std::vector<const Hesap*> tumHesaplar() const;

    std::vector<std::shared_ptr<Hesap>> hesaplar_;
    std::vector<std::unique_ptr<Musteri>> musteriler_;
    Tarih bugun_{2026, 11, 30};
};

}  // namespace banka
