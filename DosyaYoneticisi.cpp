#include "DosyaYoneticisi.h"
#include "Araclar.h"
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

using namespace std;
using namespace std;

DosyaYoneticisi::DosyaYoneticisi(const string& k) : klasor(k) {}

vector<string> DosyaYoneticisi::satirlar(const string& ad, bool zorunlu) const {
    vector<string> v;
    ifstream f(yol(ad).c_str());
    if (!f) {
        if (zorunlu) throw runtime_error("Dosya acilamadi: " + yol(ad));
        return v;
    }
    string s;
    while (getline(f, s)) {
        if (s.compare(0, 3, "\xEF\xBB\xBF") == 0) s.erase(0, 3);   // UTF-8 BOM
        s = Araclar::kirp(s);
        if (!s.empty()) v.push_back(s);
    }
    if (f.bad()) throw runtime_error("Dosya okunamadi: " + yol(ad));
    return v;
}

void DosyaYoneticisi::yaz(const string& ad, const vector<string>& s) const {
    // Once gecici dosyaya yazilir; hata olursa asil dosya bozulmaz
    string hedef = yol(ad), gecici = hedef + ".tmp";
    {
        ofstream f(gecici.c_str());
        for (size_t i = 0; i < s.size(); i++) f << s[i] << "\n";
        f.flush();
        if (!f) throw runtime_error("Dosyaya yazilamadi: " + gecici);
    }
    remove(hedef.c_str());
    if (rename(gecici.c_str(), hedef.c_str()) != 0)
        throw runtime_error("Dosya guncellenemedi: " + hedef);
}

vector<vector<string> > DosyaYoneticisi::kayitlar(const string& ad) const {
    vector<string> s = satirlar(ad, true);
    vector<vector<string> > v;
    for (size_t i = 0; i < s.size(); i++) v.push_back(Araclar::bol(s[i], ';'));
    return v;
}

vector<Blok> DosyaYoneticisi::bloklar(const string& ad) const {
    vector<Blok> v;
    ifstream f(yol(ad).c_str());
    if (!f) return v;
    Blok k;
    string s;
    while (getline(f, s)) {
        if (s.compare(0, 3, "\xEF\xBB\xBF") == 0) s.erase(0, 3);
        s = Araclar::kirp(s);
        if (s.empty()) {                      // bos satir kaydi bitirir
            if (!k.empty()) v.push_back(k);
            k.clear();
            continue;
        }
        size_t p = s.find('=');
        if (p == string::npos) throw runtime_error(ad + " bozuk satir: " + s);
        k[Araclar::kirp(s.substr(0, p))] = Araclar::kirp(s.substr(p + 1));
    }
    if (f.bad()) throw runtime_error("Dosya okunamadi: " + yol(ad));
    if (!k.empty()) v.push_back(k);
    return v;
}

vector<StajBasvurusu> DosyaYoneticisi::basvurular() const {
    vector<Blok> k = bloklar("basvurular.txt");
    vector<vector<string> > ogr = kayitlar("ogrenciler.txt");
    vector<StajBasvurusu> v;
    for (size_t i = 0; i < k.size(); i++) {
        StajBasvurusu b;
        if (!StajBasvurusu::bloktanOku(k[i], b)) throw runtime_error("basvurular.txt eksik/bozuk kayit iceriyor.");
        for (size_t j = 0; j < ogr.size(); j++)
            if (ogr[j].size() >= 3 && ogr[j][0] == b.getOgrenciNo()) b.setAd(ogr[j][1], ogr[j][2]);
        v.push_back(b);
    }
    return v;
}

bool DosyaYoneticisi::basvuruBul(int no, StajBasvurusu& b) const {
    vector<StajBasvurusu> v = basvurular();
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].getNo() == no) { b = v[i]; return true; }
    return false;
}

void DosyaYoneticisi::basvuruKaydet(const StajBasvurusu& b) const {
    vector<StajBasvurusu> v = basvurular();
    vector<string> s;
    bool bulundu = false;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].getNo() == b.getNo()) { v[i] = b; bulundu = true; }
        s.push_back(v[i].blogaCevir() + "\n");
    }
    if (!bulundu) s.push_back(b.blogaCevir() + "\n");
    yaz("basvurular.txt", s);
}

int DosyaYoneticisi::yeniBasvuruNo() const {
    vector<StajBasvurusu> v = basvurular();
    int enBuyuk = 1000;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].getNo() > enBuyuk) enBuyuk = v[i].getNo();
    return enBuyuk + 1;
}

vector<StajSonucu> DosyaYoneticisi::sonuclar() const {
    vector<Blok> k = bloklar("staj_sonuclari.txt");
    vector<StajSonucu> v;
    for (size_t i = 0; i < k.size(); i++) {
        Blok& p = k[i];
        StajSonucu r;
        if (!Araclar::sayiCoz(p["basvuruNo"], r.basvuruNo) || !Araclar::sayiCoz(p["basvurulanGun"], r.basvurulan) ||
            !Araclar::sayiCoz(p["hesaplananIsGunu"], r.hesaplanan) ||
            !Araclar::sayiCoz(p["fiiliStajGunu"], r.fiili) || !Araclar::sayiCoz(p["kabulEdilenGun"], r.kabul))
            throw runtime_error("staj_sonuclari.txt bozuk kayit iceriyor.");
        r.ogrenciNo = p["ogrenciNo"]; r.kurum = p["kurumAdi"];
        r.adSoyad = p["ad"] + " " + p["soyad"];
        v.push_back(r);
    }
    return v;
}

void DosyaYoneticisi::sonucKaydet(const StajSonucu& y) const {
    vector<StajSonucu> v = sonuclar();
    bool bulundu = false;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].basvuruNo == y.basvuruNo) { v[i] = y; bulundu = true; }
    if (!bulundu) v.push_back(y);
    vector<string> s;
    for (size_t i = 0; i < v.size(); i++) {
        size_t bosluk = v[i].adSoyad.rfind(' ');
        ostringstream o;
        o << "basvuruNo=" << v[i].basvuruNo << "\nogrenciNo=" << v[i].ogrenciNo
          << "\nad=" << v[i].adSoyad.substr(0, bosluk) << "\nsoyad=" << v[i].adSoyad.substr(bosluk + 1)
          << "\nkurumAdi=" << v[i].kurum << "\nbasvurulanGun=" << v[i].basvurulan
          << "\nhesaplananIsGunu=" << v[i].hesaplanan << "\nfiiliStajGunu=" << v[i].fiili
          << "\nkabulEdilenGun=" << v[i].kabul << "\n";
        s.push_back(o.str());
    }
    yaz("staj_sonuclari.txt", s);
}

void DosyaYoneticisi::degerlendirmeKaydet(int no, const string& blok) const {
    vector<Blok> eski = bloklar("degerlendirmeler.txt");
    vector<string> s;
    for (size_t i = 0; i < eski.size(); i++) {
        int n;
        if (Araclar::sayiCoz(eski[i]["basvuruNo"], n) && n == no) continue;
        string m;
        for (Blok::const_iterator it = eski[i].begin(); it != eski[i].end(); ++it)
            m += it->first + "=" + it->second + "\n";
        s.push_back(m);
    }
    s.push_back(blok + "\n");
    yaz("degerlendirmeler.txt", s);
}

int DosyaYoneticisi::isGunuHesapla(const Tarih& bas, const Tarih& bit, bool cumartesi) const {
    vector<string> s = satirlar("resmi_tatiller.txt", true);
    set<long> tatil;
    for (size_t i = 0; i < s.size(); i++) {
        Tarih t;
        if (!Tarih::coz(s[i], t)) throw runtime_error("resmi_tatiller.txt gecersiz tarih: " + s[i]);
        tatil.insert(t.seriNo());
    }
    int n = 0;
    for (Tarih t = bas; t.seriNo() <= bit.seriNo(); t = t.sonraki()) {
        int g = t.haftaninGunu();
        if (g == 0 || (g == 6 && !cumartesi) || tatil.count(t.seriNo())) continue;
        n++;
    }
    return n;
}

bool DosyaYoneticisi::tatilDonemindeMi(const Tarih& bas, const Tarih& bit) const {
    vector<vector<string> > v = kayitlar("tatil_donemleri.txt");
    for (size_t i = 0; i < v.size(); i++) {
        Tarih a, b;
        if (v[i].size() < 2 || !Tarih::coz(v[i][0], a) || !Tarih::coz(v[i][1], b))
            throw runtime_error("tatil_donemleri.txt bozuk satir iceriyor.");
        if (bas.seriNo() >= a.seriNo() && bit.seriNo() <= b.seriNo()) return true;
    }
    return false;
}
