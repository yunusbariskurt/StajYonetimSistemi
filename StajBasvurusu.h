#ifndef STAJBASVURUSU_H
#define STAJBASVURUSU_H
#include <string>
#include <vector>
#include "Blok.h"
#include "Tarih.h"
using namespace std;

enum Alan { KURUM, ADRES, FAALIYET, TELEFON, EPOSTA, WEB, YETKILI_AD, YETKILI_GOREV,
            YETKILI_EPOSTA, MUHENDIS_UNVAN, ALAN_SAYISI };

class StajBasvurusu {
private:
    int basvuruNo;
    string ogrenciNo, ad, soyad;
    string bilgi[ALAN_SAYISI];
    bool arge, cumartesi;
    Tarih basvuruTarihi, baslangic, bitis;
    int talepGun, hesaplananGun;
    string durum, aciklama;
    bool sonlandirmaUygun;   // komisyon sonlandirmayi degerlendirmeye aldi mi
public:
    StajBasvurusu();
    StajBasvurusu(int no, const string& ogrNo, const string& ad, const string& soyad);

    int getNo() const { return basvuruNo; }
    string getOgrenciNo() const { return ogrenciNo; }
    string getAdSoyad() const { return ad + " " + soyad; }
    string getBilgi(Alan a) const { return bilgi[a]; }
    bool getArge() const { return arge; }
    bool getCumartesi() const { return cumartesi; }
    Tarih getBasvuruTarihi() const { return basvuruTarihi; }
    Tarih getBaslangic() const { return baslangic; }
    Tarih getBitis() const { return bitis; }
    int getTalepGun() const { return talepGun; }
    int getHesaplananGun() const { return hesaplananGun; }
    string getDurum() const { return durum; }
    string getAciklama() const { return aciklama; }
    bool getSonlandirmaUygun() const { return sonlandirmaUygun; }

    void setAd(const string& a, const string& s) { ad = a; soyad = s; }
    void setBilgi(Alan a, const string& v) { bilgi[a] = v; }
    void setKosullar(bool ar, bool cmt) { arge = ar; cumartesi = cmt; }
    void setTarihler(const Tarih& basv, const Tarih& bas, const Tarih& bit) {
        basvuruTarihi = basv; baslangic = bas; bitis = bit;
    }
    void setGunler(int talep, int hesap) { talepGun = talep; hesaplananGun = hesap; }
    void setDurum(const string& d, const string& acik = "") { durum = d; aciklama = acik; }
    void setSonlandirmaUygun(bool u) { sonlandirmaUygun = u; }

    string blogaCevir() const;
    static bool bloktanOku(const Blok& k, StajBasvurusu& b);
    void yazdir() const;
    static const char* alanAdi(Alan a);
};
#endif
