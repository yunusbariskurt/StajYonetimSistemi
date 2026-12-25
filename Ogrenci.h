#ifndef OGRENCI_H
#define OGRENCI_H
#include "Kullanici.h"
using namespace std;

class Ogrenci : public Kullanici {
private:
    string bolum;
    int yariyil, oncekiGun;
    bool donemIciIzni;

    void yeniBasvuru(DosyaYoneticisi& dy);
    void basvurulariGoster(DosyaYoneticisi& dy) const;
    void iadeDuzenle(DosyaYoneticisi& dy);
    void sonlandir(DosyaYoneticisi& dy);
    void sonucGoster(DosyaYoneticisi& dy) const;
    bool kendiBasvurum(DosyaYoneticisi& dy, StajBasvurusu& b) const;
    bool formDoldur(DosyaYoneticisi& dy, StajBasvurusu& b, bool duzenleme) const;
public:
    Ogrenci(const string& no, const string& ad, const string& soyad,
            const string& bolum, int yariyil, int oncekiGun, bool donemIci);
    void menuGoster() const override;
    void islemYap(int secim, DosyaYoneticisi& dy) override;
    int enBuyukSecim() const override { return 5; }
};
#endif
