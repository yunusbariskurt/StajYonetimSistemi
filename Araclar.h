#ifndef ARACLAR_H
#define ARACLAR_H
#include <string>
#include <vector>
using namespace std;

// Ortak yardimci fonksiyonlar (girdi alma ve metin isleme)
namespace Araclar {
    string kirp(const string& s);
    string sadelestir(const string& s);  // kucuk harf, Turkce karaktersiz
    vector<string> bol(const string& s, char ayrac);
    bool sayiCoz(const string& s, int& sonuc);
    string satirOku(const string& soru, bool zorunlu = true);
    int sayiOku(const string& soru, int enAz, int enCok);
    bool evetHayir(const string& soru);
}
#endif
