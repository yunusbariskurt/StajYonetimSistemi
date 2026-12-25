#include "Ogrenci.h"
#include "Araclar.h"
#include "StajSonlandirma.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace std;

using namespace Araclar;

Ogrenci::Ogrenci(const string& no, const string& a, const string& s,
                 const string& b, int y, int onceki, bool izin)
    : Kullanici(no, "", a, s), bolum(b), yariyil(y), oncekiGun(onceki), donemIciIzni(izin) {}

void Ogrenci::menuGoster() const {
    cout << "\n========== OGRENCI PANELI ==========\n"
         << "1. Yeni Staj Basvurusu\n2. Basvurularimi Goruntule\n3. Iade Edilen Basvuruyu Duzenle\n"
         << "4. Staj Sonlandirma Islemi\n5. Staj Sonucumu Goruntule\n0. Cikis\n";
}

void Ogrenci::islemYap(int secim, DosyaYoneticisi& dy) {
    switch (secim) {
        case 1: yeniBasvuru(dy); break;
        case 2: basvurulariGoster(dy); break;
        case 3: iadeDuzenle(dy); break;
        case 4: sonlandir(dy); break;
        case 5: sonucGoster(dy); break;
    }
}

// Yalnizca ogrencinin KENDI basvurusunu dondurur
bool Ogrenci::kendiBasvurum(DosyaYoneticisi& dy, StajBasvurusu& b) const {
    int no = sayiOku("Basvuru No", 1, 999999999);
    if (dy.basvuruBul(no, b) && b.getOgrenciNo() == getKullaniciAdi()) return true;
    cout << "Size ait bu numarada bir basvuru bulunamadi.\n";
    return false;
}

static bool muhendisUygunMu(const string& unvan) {
    string u = sadelestir(unvan);
    if (u.find("muhendis") == string::npos) return false;
    return u.find("bilgisayar") != string::npos || u.find("yazilim") != string::npos ||
           u.find("elektronik") != string::npos;   // yalnizca "Elektrik" yetmez
}

static Tarih tarihOku(const string& soru) {
    Tarih t;
    while (!Tarih::coz(satirOku(soru + " (GG.AA.YYYY)"), t)) cout << "Gecersiz tarih.\n";
    return t;
}

bool Ogrenci::formDoldur(DosyaYoneticisi& dy, StajBasvurusu& b, bool duzenleme) const {
    if (duzenleme) cout << "Degistirmek istemediginiz alanda Enter'a basin.\n";
    for (int i = 0; i < ALAN_SAYISI; i++) {
        Alan a = static_cast<Alan>(i);
        string soru = StajBasvurusu::alanAdi(a);
        if (duzenleme) soru += " [" + b.getBilgi(a) + "]";
        string v = satirOku(soru, !duzenleme && a != WEB);
        if (!v.empty() || !duzenleme) b.setBilgi(a, v);
    }
    bool arge = evetHayir("AR-GE faaliyeti var mi?");
    bool cmt = evetHayir("Cumartesi calisiliyor mu?");
    b.setKosullar(arge, cmt);
    Tarih bugun = Tarih::bugun();
    cout << "Basvuru tarihi: " << bugun.metin() << "\n";
    Tarih bas = tarihOku("Staj baslangic tarihi");
    Tarih bit = tarihOku("Staj bitis tarihi");
    int talep = sayiOku("Talep edilen is gunu", 1, 366);

    vector<string> hata;
    if (!muhendisUygunMu(b.getBilgi(MUHENDIS_UNVAN)))
        hata.push_back("Yetkili muhendis unvani uygun degil.");
    int hesap = 0;
    if (bit.seriNo() < bas.seriNo() || bit.seriNo() - bas.seriNo() > 366) {
        hata.push_back("Baslangic/bitis tarihleri gecersiz.");
    } else {
        hesap = dy.isGunuHesapla(bas, bit, cmt);
        cout << "Tarihlerden hesaplanan is gunu: " << hesap << "\n";
        if (hesap != talep)
            cout << "UYARI: Talep edilen (" << talep << ") ile hesaplanan (" << hesap << ") uyusmuyor.\n";
        if (talep < 10 || hesap < 10) hata.push_back("Staj en az 10 is gunu olmalidir.");
        if (!donemIciIzni && !dy.tatilDonemindeMi(bas, bit))
            hata.push_back("Staj yaz veya yariyil tatilinde yapilmalidir.");
    }
    if (bas.seriNo() - bugun.seriNo() < 20)
        hata.push_back("Basvuru, baslangictan en az 20 gun once yapilmalidir.");

    // Ayni kurum: degerlendirilmis stajlarda kabul edilen, digerlerinde basvurulan gun
    string kurum = sadelestir(b.getBilgi(KURUM));
    int ayniKurum = 0;
    vector<StajSonucu> s = dy.sonuclar();
    for (size_t i = 0; i < s.size(); i++)
        if (s[i].ogrenciNo == getKullaniciAdi() && sadelestir(s[i].kurum) == kurum) ayniKurum += s[i].kabul;
    vector<StajBasvurusu> v = dy.basvurular();
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].getNo() != b.getNo() && v[i].getOgrenciNo() == getKullaniciAdi() &&
            sadelestir(v[i].getBilgi(KURUM)) == kurum && v[i].getDurum() != "STAJ_DEGERLENDIRILDI" &&
            v[i].getDurum() != "BASVURU_IADE")
            ayniKurum += v[i].getTalepGun();
    int sinir = arge ? 60 : 40;
    if (ayniKurum + talep > sinir) {
        ostringstream o;
        o << "Ayni kurum siniri asiliyor: mevcut " << ayniKurum << " + yeni " << talep << " > " << sinir;
        hata.push_back(o.str());
    }

    if (!hata.empty()) {
        cout << "\nBasvuru kaydedilmedi:\n";
        for (size_t i = 0; i < hata.size(); i++) cout << " - " << hata[i] << "\n";
        return false;
    }
    b.setTarihler(bugun, bas, bit);
    b.setGunler(talep, hesap);
    b.setDurum("BASVURU_BEKLIYOR");
    return true;
}

void Ogrenci::yeniBasvuru(DosyaYoneticisi& dy) {
    if (yariyil < 4) {
        cout << "Basvuru reddedildi: en az 4 yariyil tamamlanmalidir.\n";
        return;
    }
    StajBasvurusu b(dy.yeniBasvuruNo(), getKullaniciAdi(), ad, soyad);
    if (!formDoldur(dy, b, false)) return;
    dy.basvuruKaydet(b);
    cout << "Basvuru olusturuldu. Basvuru No: " << b.getNo() << "\n";
}

void Ogrenci::basvurulariGoster(DosyaYoneticisi& dy) const {
    vector<StajBasvurusu> v = dy.basvurular();
    bool var = false;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].getOgrenciNo() == getKullaniciAdi()) { v[i].yazdir(); var = true; }
    if (!var) cout << "Kayitli basvurunuz yok.\n";
}

void Ogrenci::iadeDuzenle(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!kendiBasvurum(dy, b)) return;
    if (b.getDurum() != "BASVURU_IADE") {
        cout << "Yalnizca BASVURU_IADE durumundaki basvurular duzenlenebilir.\n";
        return;
    }
    cout << "Iade gerekcesi: " << b.getAciklama() << "\n";
    if (yariyil < 4) { cout << "En az 4 yariyil tamamlanmalidir.\n"; return; }
    if (!formDoldur(dy, b, true)) return;
    dy.basvuruKaydet(b);
    cout << "Basvuru yeniden komisyona gonderildi.\n";
}

void Ogrenci::sonlandir(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!kendiBasvurum(dy, b)) return;
    if (b.getDurum() != "BASVURU_ONAYLANDI" && b.getDurum() != "SONLANDIRMA_IADE") {
        cout << "Islem engellendi: yalnizca onaylanmis (veya iade edilen sonlandirma) kayitlar. Durum: "
             << b.getDurum() << "\n";
        return;
    }
    if (b.getDurum() == "SONLANDIRMA_IADE") cout << "Iade gerekcesi: " << b.getAciklama() << "\n";
    if (b.getBitis().seriNo() > Tarih::bugun().seriNo()) {
        cout << "Staj henuz tamamlanmadi (bitis: " << b.getBitis().metin() << ").\n";
        return;
    }
    ostringstream ad_;
    ad_ << "sonlandirma_" << b.getNo() << ".txt";
    StajSonlandirma s;
    if (!s.dosyadanOku(dy.yol(ad_.str()))) {
        cout << "Sonlandirma dosyasi bulunamadi veya okunamadi: " << ad_.str() << "\n";
        return;
    }
    vector<string> hata = s.kontrolEt(b);
    if (!hata.empty()) {
        cout << "Sonlandirma tamamlanamadi:\n";
        for (size_t i = 0; i < hata.size(); i++) cout << " - " << hata[i] << "\n";
        return;
    }
    if (s.getFiiliGun() < b.getTalepGun())
        cout << "Bilgi: Fiili gun (" << s.getFiiliGun() << ") basvurulan gunden (" << b.getTalepGun() << ") az.\n";
    b.setDurum("SONLANDIRMA_BEKLIYOR");
    b.setSonlandirmaUygun(false);
    dy.basvuruKaydet(b);
    cout << "Sonlandirma talebi komisyona gonderildi.\n";
}

void Ogrenci::sonucGoster(DosyaYoneticisi& dy) const {
    vector<StajSonucu> s = dy.sonuclar();
    int toplam = oncekiGun;
    bool var = false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i].ogrenciNo != getKullaniciAdi()) continue;
        var = true;
        toplam += s[i].kabul;
        cout << "========================================\n STAJ DEGERLENDIRME SONUCU\n"
             << "========================================\n"
             << "Ogrenci No : " << s[i].ogrenciNo << "\nAd Soyad : " << s[i].adSoyad
             << "\nKurum : " << s[i].kurum << "\nBasvurulan Gun : " << s[i].basvurulan
             << "\nHesaplanan Is Gunu : " << s[i].hesaplanan << "\nFiili Staj Gunu : " << s[i].fiili
             << "\nKabul Edilen Gun : " << s[i].kabul << "\nDurum : STAJ_DEGERLENDIRILDI\n"
             << "========================================\n";
    }
    if (!var) cout << "Degerlendirilmis staj sonucunuz yok.\n";
    cout << "Toplam kabul edilen gun: " << toplam << " / 60, kalan: " << (toplam >= 60 ? 0 : 60 - toplam) << "\n";
}
