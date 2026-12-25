#ifndef TARIH_H
#define TARIH_H
#include <string>
using namespace std;

class Tarih {
private:
    int gun, ay, yil;
public:
    Tarih(int g = 1, int a = 1, int y = 2000);
    static bool coz(const string& s, Tarih& t);   // GG.AA.YYYY
    static Tarih bugun();
    long seriNo() const;          // 01.01.1970'ten itibaren gun sayisi
    int haftaninGunu() const;     // 0 = Pazar, 6 = Cumartesi
    Tarih sonraki() const;
    string metin() const;
};
#endif
