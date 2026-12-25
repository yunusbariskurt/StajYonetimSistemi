#include "StajBasvurusu.h"
#include "Araclar.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace std;

StajBasvurusu::StajBasvurusu()
    : basvuruNo(0), arge(false), cumartesi(false), talepGun(0), hesaplananGun(0),
      durum("BASVURU_BEKLIYOR"), sonlandirmaUygun(false) {}

StajBasvurusu::StajBasvurusu(int no, const string& o, const string& a, const string& s)
    : basvuruNo(no), ogrenciNo(o), ad(a), soyad(s), arge(false), cumartesi(false),
      talepGun(0), hesaplananGun(0), durum("BASVURU_BEKLIYOR"), sonlandirmaUygun(false) {}

const char* StajBasvurusu::alanAdi(Alan a) {
    static const char* adlar[] = {"Kurum/kurulus adi", "Kurum adresi", "Uretim/hizmet alani",
        "Telefon numarasi", "Kurum e-postasi", "Web adresi (yoksa bos birakin)",
        "Yetkili kisinin adi soyadi", "Yetkili kisinin gorevi ve unvani",
        "Yetkili kisinin e-postasi", "Yetkili muhendisin unvani"};
    return adlar[a];
}

static const char* DOSYA_ANAHTARI[] = {"kurumAdi", "kurumAdresi", "uretimHizmetAlani", "telefon",
    "eposta", "web", "yetkiliAdSoyad", "yetkiliGorevUnvan", "yetkiliEposta", "muhendisUnvani"};

static string al(const Blok& k, const string& anahtar) {
    Blok::const_iterator it = k.find(anahtar);
    return it == k.end() ? "" : it->second;
}

string StajBasvurusu::blogaCevir() const {
    ostringstream o;
    o << "basvuruNo=" << basvuruNo << "\nogrenciNo=" << ogrenciNo << "\n";
    for (int i = 0; i < ALAN_SAYISI; i++) o << DOSYA_ANAHTARI[i] << '=' << bilgi[i] << "\n";
    o << "arge=" << arge << "\ncumartesiCalisma=" << cumartesi
      << "\nbasvuruTarihi=" << basvuruTarihi.metin() << "\nbaslangicTarihi=" << baslangic.metin()
      << "\nbitisTarihi=" << bitis.metin() << "\ntalepEdilenGun=" << talepGun
      << "\nhesaplananIsGunu=" << hesaplananGun << "\ndurum=" << durum
      << "\niadeGerekcesi=" << aciklama << "\nsonlandirmaUygun=" << sonlandirmaUygun;
    return o.str();
}

// Ad ve soyad dosyada tutulmaz; ogrenciler.txt'den setAd ile atanir
bool StajBasvurusu::bloktanOku(const Blok& k, StajBasvurusu& b) {
    if (!Araclar::sayiCoz(al(k, "basvuruNo"), b.basvuruNo)) return false;
    b.ogrenciNo = al(k, "ogrenciNo");
    for (int i = 0; i < ALAN_SAYISI; i++) b.bilgi[i] = al(k, DOSYA_ANAHTARI[i]);
    b.arge = al(k, "arge") == "1";
    b.cumartesi = al(k, "cumartesiCalisma") == "1";
    if (!Tarih::coz(al(k, "basvuruTarihi"), b.basvuruTarihi) ||
        !Tarih::coz(al(k, "baslangicTarihi"), b.baslangic) ||
        !Tarih::coz(al(k, "bitisTarihi"), b.bitis)) return false;
    if (!Araclar::sayiCoz(al(k, "talepEdilenGun"), b.talepGun) ||
        !Araclar::sayiCoz(al(k, "hesaplananIsGunu"), b.hesaplananGun)) return false;
    b.durum = al(k, "durum");
    b.aciklama = al(k, "iadeGerekcesi");
    b.sonlandirmaUygun = al(k, "sonlandirmaUygun") == "1";
    return !b.ogrenciNo.empty() && !b.durum.empty();
}

void StajBasvurusu::yazdir() const {
    cout << "----------------------------------------\n"
              << "Basvuru No : " << basvuruNo << "\nOgrenci    : " << getAdSoyad() << " (" << ogrenciNo << ")\n";
    for (int i = 0; i < ALAN_SAYISI; i++)
        cout << alanAdi(static_cast<Alan>(i)) << " : " << bilgi[i] << "\n";
    cout << "AR-GE faaliyeti : " << (arge ? "Evet" : "Hayir")
              << "\nCumartesi calisma : " << (cumartesi ? "Evet" : "Hayir")
              << "\nBasvuru tarihi : " << basvuruTarihi.metin()
              << "\nStaj tarihleri : " << baslangic.metin() << " - " << bitis.metin()
              << "\nTalep edilen / hesaplanan is gunu : " << talepGun << " / " << hesaplananGun
              << "\nDurum : " << durum << "\n";
    if (!aciklama.empty()) cout << "Komisyon aciklamasi : " << aciklama << "\n";
}
