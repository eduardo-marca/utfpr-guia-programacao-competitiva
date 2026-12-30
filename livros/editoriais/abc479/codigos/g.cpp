#include <bits/stdc++.h>
using namespace std;

struct Fracao {
    long long p, q;  // p / q, com q > 0
};

// Mínimo, sobre todo m real, de |a[0] m - b[0]| + |a[1] m - b[1]| + ...
Fracao menor_soma(const vector<long long>& a, const vector<long long>& b) {
    vector<pair<long long, long long>> retas;  // (a, b), com a > 0
    long long peso_total = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] == 0) continue;  // termo constante: não influi em m
        if (a[i] > 0) retas.push_back({a[i], b[i]});
        else retas.push_back({-a[i], -b[i]});
        peso_total += abs(a[i]);
    }

    long long p = 0, q = 1;  // m = p / q
    if (!retas.empty()) {
        // Ordena por b / a, sem dividir.
        sort(retas.begin(), retas.end(), [](const auto& x, const auto& y) {
            return x.second * y.first < y.second * x.first;
        });
        // Mediana ponderada: o primeiro ponto que junta metade do peso.
        long long peso = 0;
        for (auto [ai, bi] : retas) {
            peso += ai;
            if (2 * peso >= peso_total) {
                p = bi;
                q = ai;
                break;
            }
        }
    }

    long long soma = 0;  // no máximo 2e5 * 2e12 = 4e17
    for (int i = 0; i < (int)a.size(); i++) soma += abs(a[i] * p - b[i] * q);
    return {soma, q};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;

    Fracao vertical = menor_soma(a, b);    // só os d_i mudam
    Fracao horizontal = menor_soma(b, a);  // só os c_i mudam

    // Compara as frações: os produtos passam de 64 bits.
    Fracao r = vertical;
    if ((__int128)horizontal.p * vertical.q < (__int128)vertical.p * horizontal.q)
        r = horizontal;
    long long g = gcd(r.p, r.q);  // se p = 0, g = q e sai 0 1
    cout << r.p / g << ' ' << r.q / g << '\n';
}
