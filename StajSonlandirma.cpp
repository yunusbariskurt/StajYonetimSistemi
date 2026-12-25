#include "StajSonlandirma.h"
#include "Araclar.h"
#include <fstream>
#include <iostream>

using namespace std;
using namespace std;

static const char* ANAHTARLAR[] = {"basvuruNo", "ogrenciNo", "stajDefteriTeslim",
    "muhendisBelgesiTeslim", "imzalarTam", "sigortaUygun", "fiiliStajGunu", "projeAdi",
    "projeAciklamasi", "raporAciklamasi", "isYeriPuani"};

bool StajSonlandirma::dosyadanOku(const string& yol) {
    ifstream f(yol.c_str());
    if (!f) return false;
    veri.clear();
    string s;
    while (getline(f, s)) {
        size_t p = s.find('=');
        if (p != string::npos) veri[Araclar::kirp(s.substr(0, p))] = Araclar::kirp(s.substr(p + 1));
    }
    return !f.bad();
}

int StajSonlandirma::sayi(const string& a) const {
    map<string, string>::const_iterator it = veri.find(a);
    int n;
    return (it != veri.end() && Araclar::sayiCoz(it->second, n)) ? n : -1;
}

vector<string> StajSonlandirma::kontrolEt(const StajBasvurusu& b) const {
    vector<string> h;
    for (int i = 0; i < 11; i++) {
        map<string, string>::const_iterator it = veri.find(ANAHTARLAR[i]);
        if (it == veri.end() || it->second.empty()) h.push_back(string("Eksik alan: ") + ANAHTARLAR[i]);
    }
    if (sayi("basvuruNo") != b.getNo()) h.push_back("Basvuru numarasi eslesmiyor.");
    map<string, string>::const_iterator o = veri.find("ogrenciNo");
    if (o == veri.end() || o->second != b.getOgrenciNo()) h.push_back("Ogrenci numarasi eslesmiyor.");
    if (sayi("stajDefteriTeslim") != 1) h.push_back("Staj defteri teslim edilmemis.");
    if (sayi("muhendisBelgesiTeslim") != 1) h.push_back("Muhendis belgesi teslim edilmemis.");
    if (sayi("imzalarTam") != 1) h.push_back("Imzalar eksik.");
    if (sayi("sigortaUygun") != 1) h.push_back("Sigorta bilgisi uygun degil.");
    if (getFiiliGun() <= 0) h.push_back("Fiili staj gunu gecersiz.");
    else if (getFiiliGun() > b.getTalepGun()) h.push_back("Fiili staj gunu basvurulan gunden fazla (tutarsiz).");
    if (getIsYeriPuani() < 0 || getIsYeriPuani() > 100) h.push_back("Is yeri puani 0-100 araliginda olmali.");
    return h;
}

void StajSonlandirma::yazdir() const {
    cout << "--- Sonlandirma Dosyasi ---\n";
    for (map<string, string>::const_iterator it = veri.begin(); it != veri.end(); ++it)
        cout << it->first << " = " << it->second << "\n";
}
