#ifndef STAJDEGERLENDIRME_H
#define STAJDEGERLENDIRME_H
#include <string>
using namespace std;

class StajDegerlendirme {
private:
    int basvuruNo;
    int proje, duzen, sunum, icerik, mulakat, isYeri;
public:
    StajDegerlendirme(int no, int proje, int duzen, int sunum, int icerik, int mulakat, int isYeri);
    double puanHesapla() const;
    int kabulGunHesapla(int onaylanan, int hesaplanan, int fiili) const;
    int getNo() const { return basvuruNo; }
    string blogaCevir(const string& ogrenciNo, int kabul) const;
};
#endif
