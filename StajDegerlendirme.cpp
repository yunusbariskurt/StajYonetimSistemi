#include "StajDegerlendirme.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

using namespace std;
using namespace std;

StajDegerlendirme::StajDegerlendirme(int no, int p, int d, int s, int i, int m, int y)
    : basvuruNo(no), proje(p), duzen(d), sunum(s), icerik(i), mulakat(m), isYeri(y) {
    const int puanlar[] = {p, d, s, i, m, y};
    for (int k = 0; k < 6; k++)
        if (puanlar[k] < 0 || puanlar[k] > 100)
            throw out_of_range("Puanlar 0-100 araliginda olmalidir.");
}

double StajDegerlendirme::puanHesapla() const {
    // Agirliklar tam sayi olarak toplanir; yuvarlama hatasi olusmaz
    return (15 * proje + 5 * duzen + 5 * sunum + 15 * icerik + 40 * mulakat + 20 * isYeri) / 100.0;
}

int StajDegerlendirme::kabulGunHesapla(int onaylanan, int hesaplanan, int fiili) const {
    int gd = min(onaylanan, min(hesaplanan, fiili));
    // Gk = P/100 * Gd ; kesirli sonuc asagi yuvarlanir
    int toplam = 15 * proje + 5 * duzen + 5 * sunum + 15 * icerik + 40 * mulakat + 20 * isYeri;
    return toplam * gd / 10000;
}

string StajDegerlendirme::blogaCevir(const string& ogrenciNo, int kabul) const {
    ostringstream o;
    o << "basvuruNo=" << basvuruNo << "\nogrenciNo=" << ogrenciNo << "\nprojePuani=" << proje
      << "\nduzenPuani=" << duzen << "\nsunumPuani=" << sunum << "\nicerikPuani=" << icerik
      << "\nmulakatPuani=" << mulakat << "\nisYeriPuani=" << isYeri
      << "\ntoplamPuan=" << puanHesapla() << "\nkabulEdilenGun=" << kabul;
    return o.str();
}
