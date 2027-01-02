#include <bits/stdc++.h>
using namespace std;

struct Ponto {
    long double x, y, z;
};

long double dist(Ponto a, Ponto b) {
    long double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return sqrtl(dx * dx + dy * dy + dz * dz);
}

// Ponto que já andou a fração f do segmento de a até b.
Ponto no_meio(Ponto a, Ponto b, long double f) {
    return {a.x + (b.x - a.x) * f, a.y + (b.y - a.y) * f,
            a.z + (b.z - a.z) * f};
}

void imprime(long double t, Ponto p) {
    cout << fixed << setprecision(10);
    cout << "YES\n" << t << '\n' << p.x << ' ' << p.y << ' ' << p.z << '\n';
}

int main() {
    int n;
    cin >> n;
    vector<Ponto> v(n + 1);
    for (auto& a : v) cin >> a.x >> a.y >> a.z;
    long double vp, vs;
    Ponto harry;
    cin >> vp >> vs >> harry.x >> harry.y >> harry.z;

    const long double EPS = 1e-9;
    if (dist(harry, v[0]) < EPS) {
        imprime(0, v[0]);
        return 0;
    }
    long double t = 0;  // instante em que o pomo chega a v[i]
    for (int i = 0; i < n; i++) {
        long double duracao = dist(v[i], v[i + 1]) / vs;
        if (dist(harry, v[i + 1]) > vp * (t + duracao) + EPS) {
            t += duracao;
            continue;  // não alcança nem no fim deste segmento
        }
        long double lo = 0, hi = 1;  // fração do segmento
        for (int k = 0; k < 100; k++) {
            long double f = (lo + hi) / 2;
            Ponto pomo = no_meio(v[i], v[i + 1], f);
            if (dist(harry, pomo) <= vp * (t + duracao * f)) {
                hi = f;
            } else {
                lo = f;
            }
        }
        imprime(t + duracao * hi, no_meio(v[i], v[i + 1], hi));
        return 0;
    }
    cout << "NO\n";
}
