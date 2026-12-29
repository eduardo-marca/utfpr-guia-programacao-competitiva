#include <bits/stdc++.h>
using namespace std;

struct Ponto {
    long long x, y;
};

// 1: c está à esquerda da reta de a para b; -1: à direita; 0: sobre ela.
int lado(Ponto a, Ponto b, Ponto c) {
    long long v = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// c já está sobre a reta ab: ele fica entre a e b?
bool entre(Ponto a, Ponto b, Ponto c) {
    return min(a.x, b.x) <= c.x && c.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= c.y && c.y <= max(a.y, b.y);
}

bool cruzam(Ponto a, Ponto b, Ponto c, Ponto d) {
    int c1 = lado(a, b, c), d1 = lado(a, b, d);
    int a1 = lado(c, d, a), b1 = lado(c, d, b);
    if (c1 * d1 < 0 && a1 * b1 < 0) return true;  // cada um separa o outro
    // Senão, só se tocam se a ponta de um está no outro.
    return (c1 == 0 && entre(a, b, c)) || (d1 == 0 && entre(a, b, d)) ||
           (a1 == 0 && entre(c, d, a)) || (b1 == 0 && entre(c, d, b));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        Ponto a, b, c, d;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        cout << (cruzam(a, b, c, d) ? "YES\n" : "NO\n");
    }
}
