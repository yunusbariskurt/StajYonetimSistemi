#include "Araclar.h"
#include <cstdlib>
#include <iostream>

using namespace std;
using namespace std;

namespace Araclar {

string kirp(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    return s.substr(b, s.find_last_not_of(" \t\r\n") - b + 1);
}

string sadelestir(const string& s) {
    static const char* tr[][2] = {{"ç","c"},{"Ç","c"},{"ğ","g"},{"Ğ","g"},{"ı","i"},{"İ","i"},
                                  {"ö","o"},{"Ö","o"},{"ş","s"},{"Ş","s"},{"ü","u"},{"Ü","u"}};
    string m = kirp(s);
    for (int i = 0; i < 12; i++) {
        string eski = tr[i][0];
        size_t p;
        while ((p = m.find(eski)) != string::npos) m.replace(p, eski.size(), tr[i][1]);
    }
    string r;
    for (size_t i = 0; i < m.size(); i++) {
        char c = m[i];
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        if (c == ' ' && !r.empty() && r[r.size() - 1] == ' ') continue;
        r += c;
    }
    return r;
}

vector<string> bol(const string& s, char ayrac) {
    vector<string> v;
    size_t bas = 0, p;
    while ((p = s.find(ayrac, bas)) != string::npos) {
        v.push_back(kirp(s.substr(bas, p - bas)));
        bas = p + 1;
    }
    v.push_back(kirp(s.substr(bas)));
    return v;
}

bool sayiCoz(const string& s, int& sonuc) {
    string t = kirp(s);
    if (t.empty() || t.size() > 9) return false;
    if (t.find_first_not_of("0123456789") != string::npos) return false;
    sonuc = atoi(t.c_str());
    return true;
}

string satirOku(const string& soru, bool zorunlu) {
    while (true) {
        cout << soru << ": ";
        string s;
        if (!getline(cin, s)) {   // girdi kapandiysa sonsuz donguye girme
            cout << "\nGirdi sonlandi, program kapatiliyor.\n";
            exit(0);
        }
        s = kirp(s);
        if (s.find(';') != string::npos) cout << "';' karakteri kullanilamaz.\n";
        else if (zorunlu && s.empty()) cout << "Bu alan zorunludur.\n";
        else return s;
    }
}

int sayiOku(const string& soru, int enAz, int enCok) {
    while (true) {
        int n;
        if (sayiCoz(satirOku(soru), n) && n >= enAz && n <= enCok) return n;
        cout << "Gecersiz deger. " << enAz << " - " << enCok << " arasinda sayi giriniz.\n";
    }
}

bool evetHayir(const string& soru) {
    while (true) {
        string s = sadelestir(satirOku(soru + " (E/H)"));
        if (s == "e" || s == "evet") return true;
        if (s == "h" || s == "hayir") return false;
        cout << "Lutfen E veya H giriniz.\n";
    }
}
}
