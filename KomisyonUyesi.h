#ifndef KOMISYONUYESI_H
#define KOMISYONUYESI_H
#include "Kullanici.h"
using namespace std;

class KomisyonUyesi : public Kullanici {
private:
    void listele(DosyaYoneticisi& dy, const string& durum) const;
    bool sec(DosyaYoneticisi& dy, StajBasvurusu& b) const;
    void detay(DosyaYoneticisi& dy) const;
    void onayla(DosyaYoneticisi& dy);
    void iadeEt(DosyaYoneticisi& dy);
    void sonlandirmaIncele(DosyaYoneticisi& dy);
    void degerlendir(DosyaYoneticisi& dy);
    void sonuclariListele(DosyaYoneticisi& dy) const;
public:
    KomisyonUyesi(const string& k, const string& s, const string& adSoyad)
        : Kullanici(k, s, adSoyad, "") {}
    void menuGoster() const override;
    void islemYap(int secim, DosyaYoneticisi& dy) override;
    int enBuyukSecim() const override { return 8; }
};
#endif
