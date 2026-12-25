#ifndef KULLANICI_H
#define KULLANICI_H
#include <string>
#include "DosyaYoneticisi.h"
using namespace std;

// Soyut temel sinif
class Kullanici {
private:
    string kullaniciAdi, sifre;
protected:
    string ad, soyad;
public:
    Kullanici(const string& k, const string& s, const string& a, const string& so)
        : kullaniciAdi(k), sifre(s), ad(a), soyad(so) {}
    virtual ~Kullanici() {}
    string getKullaniciAdi() const { return kullaniciAdi; }
    string getAdSoyad() const { return soyad.empty() ? ad : ad + " " + soyad; }
    bool girisYap(const string& k, const string& s) const { return k == kullaniciAdi && s == sifre; }

    virtual void menuGoster() const = 0;
    virtual void islemYap(int secim, DosyaYoneticisi& dy) = 0;
    virtual int enBuyukSecim() const = 0;
};
#endif
