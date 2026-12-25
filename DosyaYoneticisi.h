#ifndef DOSYAYONETICISI_H
#define DOSYAYONETICISI_H
#include <string>
#include <vector>
#include "StajBasvurusu.h"
#include "Tarih.h"
using namespace std;

struct StajSonucu {
    string ogrenciNo, adSoyad;
    int basvuruNo;
    string kurum;
    int basvurulan, hesaplanan, fiili, kabul;
};

class DosyaYoneticisi {
private:
    string klasor;
    vector<string> satirlar(const string& ad, bool zorunlu) const;
    void yaz(const string& ad, const vector<string>& s) const;
    vector<Blok> bloklar(const string& ad) const;
public:
    explicit DosyaYoneticisi(const string& klasor);
    string yol(const string& ad) const { return klasor + "/" + ad; }
    vector<Blok> degerlendirmeler() const { return bloklar("degerlendirmeler.txt"); }
    vector<vector<string> > kayitlar(const string& ad) const;

    vector<StajBasvurusu> basvurular() const;
    bool basvuruBul(int no, StajBasvurusu& b) const;
    void basvuruKaydet(const StajBasvurusu& b) const;        // ekle veya guncelle
    int yeniBasvuruNo() const;

    vector<StajSonucu> sonuclar() const;
    void sonucKaydet(const StajSonucu& s) const;             // basvuru basina tek kayit
    void degerlendirmeKaydet(int no, const string& blok) const;

    // Cumartesi durumu ve resmi tatillere gore is gunu sayisi
    int isGunuHesapla(const Tarih& bas, const Tarih& bit, bool cumartesi) const;
    bool tatilDonemindeMi(const Tarih& bas, const Tarih& bit) const;
};
#endif
