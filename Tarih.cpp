#include "Tarih.h"
#include <cstdio>
#include <ctime>

using namespace std;
using namespace std;

static bool artikYil(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }
static int ayGunu(int a, int y) {
    static const int g[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    return (a == 2 && artikYil(y)) ? 29 : g[a - 1];
}

Tarih::Tarih(int g, int a, int y) : gun(g), ay(a), yil(y) {}

bool Tarih::coz(const string& s, Tarih& t) {
    if (s.size() != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) { if (s[i] != '.') return false; }
        else if (s[i] < '0' || s[i] > '9') return false;
    }
    int g, a, y;
    sscanf(s.c_str(), "%d.%d.%d", &g, &a, &y);
    if (y < 2000 || y > 2100 || a < 1 || a > 12 || g < 1 || g > ayGunu(a, y)) return false;
    t = Tarih(g, a, y);
    return true;
}

Tarih Tarih::bugun() {
    time_t z = time(0);
    tm* t = localtime(&z);
    return Tarih(t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
}

long Tarih::seriNo() const {
    int y = yil - (ay <= 2 ? 1 : 0);
    long era = y / 400;
    long yoe = y - era * 400;
    long doy = (153 * (ay + (ay > 2 ? -3 : 9)) + 2) / 5 + gun - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int Tarih::haftaninGunu() const { return static_cast<int>((seriNo() + 4) % 7); }

Tarih Tarih::sonraki() const {
    if (gun < ayGunu(ay, yil)) return Tarih(gun + 1, ay, yil);
    if (ay < 12) return Tarih(1, ay + 1, yil);
    return Tarih(1, 1, yil + 1);
}

string Tarih::metin() const {
    char b[32];
    snprintf(b, sizeof b, "%02d.%02d.%04d", gun, ay, yil);
    return b;
}
