#include "KomisyonUyesi.h"
#include "Araclar.h"
#include "StajDegerlendirme.h"
#include "StajSonlandirma.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace std;

using namespace Araclar;

void KomisyonUyesi::menuGoster() const {
    cout << "\n======== STAJ KOMISYONU PANELI ========\n"
         << "1. Bekleyen Basvurulari Listele\n2. Basvuru Detaylarini Goruntule\n3. Basvuruyu Onayla\n"
         << "4. Basvuruyu Iade Et\n5. Sonlandirma Taleplerini Listele\n6. Sonlandirma Talebini Incele\n"
         << "7. Staj Degerlendirmesi Yap\n8. Staj Sonuclarini Listele\n0. Cikis\n";
}

void KomisyonUyesi::islemYap(int secim, DosyaYoneticisi& dy) {
    switch (secim) {
        case 1: listele(dy, "BASVURU_BEKLIYOR"); break;
        case 2: detay(dy); break;
        case 3: onayla(dy); break;
        case 4: iadeEt(dy); break;
        case 5: listele(dy, "SONLANDIRMA_BEKLIYOR"); break;
        case 6: sonlandirmaIncele(dy); break;
        case 7: degerlendir(dy); break;
        case 8: sonuclariListele(dy); break;
    }
}

void KomisyonUyesi::listele(DosyaYoneticisi& dy, const string& durum) const {
    vector<StajBasvurusu> v = dy.basvurular();
    bool var = false;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].getDurum() != durum) continue;
        var = true;
        cout << v[i].getNo() << " | " << v[i].getAdSoyad() << " | " << v[i].getBilgi(KURUM)
             << " | " << v[i].getTalepGun() << " is gunu\n";
    }
    if (!var) cout << "Bekleyen kayit yok.\n";
}

bool KomisyonUyesi::sec(DosyaYoneticisi& dy, StajBasvurusu& b) const {
    if (dy.basvuruBul(sayiOku("Basvuru No", 1, 999999999), b)) return true;
    cout << "Basvuru bulunamadi.\n";
    return false;
}

void KomisyonUyesi::detay(DosyaYoneticisi& dy) const {
    StajBasvurusu b;
    if (sec(dy, b)) b.yazdir();
}

static bool bekliyorMu(const StajBasvurusu& b) {
    if (b.getDurum() == "BASVURU_BEKLIYOR") return true;
    cout << "Bu basvuru inceleme beklemiyor. Durum: " << b.getDurum() << "\n";
    return false;
}

void KomisyonUyesi::onayla(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!sec(dy, b) || !bekliyorMu(b)) return;
    b.yazdir();
    if (!evetHayir("Kurum ogrencinin egitim alaniyla iliskili ve basvuru uygun mu?")) {
        cout << "Onaylanmadi. Iade icin 4 numarali islemi kullanin.\n";
        return;
    }
    b.setDurum("BASVURU_ONAYLANDI");
    dy.basvuruKaydet(b);
    cout << "Basvuru onaylandi.\n";
}

void KomisyonUyesi::iadeEt(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!sec(dy, b) || !bekliyorMu(b)) return;
    b.setDurum("BASVURU_IADE", satirOku("Iade Gerekcesi"));
    dy.basvuruKaydet(b);
    cout << "Basvuru ogrenciye iade edildi.\n";
}

static string sonlandirmaAdi(int no) {
    ostringstream o;
    o << "sonlandirma_" << no << ".txt";
    return o.str();
}

void KomisyonUyesi::sonlandirmaIncele(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!sec(dy, b)) return;
    if (b.getDurum() != "SONLANDIRMA_BEKLIYOR") {
        cout << "Bekleyen sonlandirma talebi yok. Durum: " << b.getDurum() << "\n";
        return;
    }
    b.yazdir();
    StajSonlandirma s;
    bool okundu = s.dosyadanOku(dy.yol(sonlandirmaAdi(b.getNo())));
    vector<string> hata;
    if (okundu) { s.yazdir(); hata = s.kontrolEt(b); }
    else hata.push_back("Sonlandirma dosyasi okunamadi.");
    for (size_t i = 0; i < hata.size(); i++) cout << "HATA: " << hata[i] << "\n";
    cout << "1. Degerlendirmeye Al\n2. Iade Et\n0. Vazgec\n";
    int secim = sayiOku("Seciminiz", 0, 2);
    if (secim == 1 && !hata.empty()) {
        cout << "Eksik/tutarsiz talep degerlendirmeye alinamaz; iade ediniz.\n";
    } else if (secim == 1) {
        b.setSonlandirmaUygun(true);
        dy.basvuruKaydet(b);
        cout << "Talep degerlendirme asamasina alindi.\n";
    } else if (secim == 2) {
        b.setDurum("SONLANDIRMA_IADE", satirOku("Iade Gerekcesi"));
        b.setSonlandirmaUygun(false);
        dy.basvuruKaydet(b);
        cout << "Sonlandirma talebi iade edildi.\n";
    }
}

void KomisyonUyesi::degerlendir(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    if (!sec(dy, b)) return;
    bool tekrar = b.getDurum() == "STAJ_DEGERLENDIRILDI";
    if (!tekrar && !(b.getDurum() == "SONLANDIRMA_BEKLIYOR" && b.getSonlandirmaUygun())) {
        cout << "Once sonlandirma talebi incelenip degerlendirmeye alinmalidir.\n";
        return;
    }
    if (tekrar && !evetHayir("Daha once degerlendirilmis. Kayit guncellensin mi?")) return;
    StajSonlandirma s;
    if (!s.dosyadanOku(dy.yol(sonlandirmaAdi(b.getNo()))) || !s.kontrolEt(b).empty()) {
        cout << "Sonlandirma dosyasi eksik veya tutarsiz.\n";
        return;
    }
    cout << "Puanlari 0-100 arasinda giriniz. Is yeri puani (dosyadan): " << s.getIsYeriPuani() << "\n";
    int proje = sayiOku("Proje", 0, 100);
    int duzen = sayiOku("Duzen", 0, 100);
    int sunum = sayiOku("Sunum", 0, 100);
    int icerik = sayiOku("Icerik", 0, 100);
    int mulakat = sayiOku("Mulakat", 0, 100);
    StajDegerlendirme d(b.getNo(), proje, duzen, sunum, icerik, mulakat, s.getIsYeriPuani());
    int kabul = d.kabulGunHesapla(b.getTalepGun(), b.getHesaplananGun(), s.getFiiliGun());

    StajSonucu r;
    r.ogrenciNo = b.getOgrenciNo(); r.adSoyad = b.getAdSoyad(); r.basvuruNo = b.getNo();
    r.kurum = b.getBilgi(KURUM); r.basvurulan = b.getTalepGun();
    r.hesaplanan = b.getHesaplananGun(); r.fiili = s.getFiiliGun(); r.kabul = kabul;
    dy.degerlendirmeKaydet(b.getNo(), d.blogaCevir(b.getOgrenciNo(), kabul));
    dy.sonucKaydet(r);        // ayni basvuru icin kayit guncellenir, tekrar eklenmez
    b.setDurum("STAJ_DEGERLENDIRILDI");
    dy.basvuruKaydet(b);
    cout << "Toplam puan: " << d.puanHesapla() << " | Kabul edilen is gunu: " << kabul << "\n";
}

void KomisyonUyesi::sonuclariListele(DosyaYoneticisi& dy) const {
    vector<StajSonucu> v = dy.sonuclar();
    if (v.empty()) { cout << "Sonuc kaydi yok.\n"; return; }
    vector<Blok> d = dy.degerlendirmeler();
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i].basvuruNo << " | " << v[i].ogrenciNo << " " << v[i].adSoyad << " | " << v[i].kurum
             << " | Basvurulan " << v[i].basvurulan << ", Hesaplanan " << v[i].hesaplanan
             << ", Fiili " << v[i].fiili << ", Kabul " << v[i].kabul << "\n";
        for (size_t j = 0; j < d.size(); j++) {
            int no;
            if (sayiCoz(d[j]["basvuruNo"], no) && no == v[i].basvuruNo)
                cout << "   Proje " << d[j]["projePuani"] << ", Duzen " << d[j]["duzenPuani"]
                     << ", Sunum " << d[j]["sunumPuani"] << ", Icerik " << d[j]["icerikPuani"]
                     << ", Mulakat " << d[j]["mulakatPuani"] << ", Is yeri " << d[j]["isYeriPuani"]
                     << ", Toplam " << d[j]["toplamPuan"] << "\n";
        }
    }
}
