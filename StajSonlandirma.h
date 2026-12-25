#ifndef STAJSONLANDIRMA_H
#define STAJSONLANDIRMA_H
#include <map>
#include <string>
#include <vector>
#include "StajBasvurusu.h"
using namespace std;

class StajSonlandirma {
private:
    map<string, string> veri;
    int sayi(const string& anahtar) const;   // gecersizse -1
public:
    StajSonlandirma() {}
    bool dosyadanOku(const string& yol);
    vector<string> kontrolEt(const StajBasvurusu& b) const;  // hata listesi
    int getFiiliGun() const { return sayi("fiiliStajGunu"); }
    int getIsYeriPuani() const { return sayi("isYeriPuani"); }
    void yazdir() const;
};
#endif
