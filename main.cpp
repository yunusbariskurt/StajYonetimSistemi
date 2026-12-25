#include <exception>
#include <iostream>
#include <memory>
#include "Araclar.h"
#include "KomisyonUyesi.h"
#include "Ogrenci.h"

using namespace std;
using namespace std;

using namespace Araclar;

static unique_ptr<Kullanici> ogrenciGirisi(const DosyaYoneticisi& dy) {
    string no = satirOku("Ogrenci numarasi");
    vector<vector<string> > v = dy.kayitlar("ogrenciler.txt");
    for (size_t i = 0; i < v.size(); i++) {
        const vector<string>& p = v[i];
        int yariyil, onceki = 0;
        if (p.size() < 5 || p[0] != no || !sayiCoz(p[4], yariyil)) continue;
        if (p.size() > 5) sayiCoz(p[5], onceki);
        bool izin = p.size() > 6 && p[6] == "1";
        return unique_ptr<Kullanici>(new Ogrenci(p[0], p[1], p[2], p[3], yariyil, onceki, izin));
    }
    cout << "Ogrenci numarasi bulunamadi.\n";
    return nullptr;
}

static unique_ptr<Kullanici> komisyonGirisi(const DosyaYoneticisi& dy) {
    string k = satirOku("Kullanici adi");
    string s = satirOku("Sifre");
    vector<vector<string> > v = dy.kayitlar("komisyon.txt");
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].size() < 3) continue;
        unique_ptr<Kullanici> u(new KomisyonUyesi(v[i][0], v[i][1],
            v[i].size() > 3 ? v[i][2] + " " + v[i][3] : v[i][2]));
        if (u->girisYap(k, s)) return u;
    }
    cout << "Kullanici adi veya sifre hatali.\n";
    return nullptr;
}

// Cok bicimlilik: temel sinif referansi uzerinden turetilmis sinif fonksiyonlari cagrilir
static void oturum(Kullanici& k, DosyaYoneticisi& dy) {
    cout << "\nHos geldiniz, " << k.getAdSoyad() << "\n";
    while (true) {
        k.menuGoster();
        int secim = sayiOku("Seciminiz", 0, k.enBuyukSecim());
        if (secim == 0) return;
        try {
            k.islemYap(secim, dy);
        } catch (const exception& e) {
            cout << "HATA: " << e.what() << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    DosyaYoneticisi dy(argc > 1 ? argv[1] : "veri");
    while (true) {
        cout << "\n========================================\nSTAJ YONETIM SISTEMI\n"
             << "========================================\n"
             << "1. Ogrenci Girisi\n2. Staj Komisyonu Girisi\n0. Cikis\n";
        int secim = sayiOku("Seciminiz", 0, 2);
        if (secim == 0) break;
        try {
            unique_ptr<Kullanici> k = secim == 1 ? ogrenciGirisi(dy) : komisyonGirisi(dy);
            if (k) oturum(*k, dy);
        } catch (const exception& e) {
            cout << "HATA: " << e.what() << "\n";
        }
    }
    return 0;
}
