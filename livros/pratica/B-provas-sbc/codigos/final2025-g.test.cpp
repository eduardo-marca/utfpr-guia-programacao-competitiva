// Contra o corte mínimo por força bruta (todos os conjuntos de células), em
// todos os instantes de 0 a K.
#include "scripts/teste_solucao.hpp"
#include "final2025-g.cpp"
#undef main

int main() {
    mt19937 rng(2025);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    // valores do segundo exemplo citados no texto: t = 5, 6 e 7
    for (auto [t, r] : {pii(5, 13), pii(6, 14), pii(7, 13)}) {
        int c[] = {25, 1 + 2 * t, 18 - t, 10 + t, 2, 50 - 2 * t};
        string e = "2 3 6 0\n";
        for (int x : c) e += to_string(x) + " ";
        e += "0 0 0 0 0 0 1 1 1 2 1 2 1 3 1 3 2 3 1 1 2 1 2 1 2 2 2 2 2 3\n";
        assert(roda(e) == to_string(r) + "\n");
    }
    int dentro = 0;
    for (int rep = 0; rep < 1500; rep++) {
        int n = al(2, 4), m = al(2, n == 4 ? 3 : 4), k = al(0, 9);
        vi c(n * m), r(n * m);
        for (int i = 0; i < n * m; i++) {
            r[i] = al(-3, 3);
            c[i] = al(0, 12) + max(0, -r[i] * k);
        }
        vector<array<int, 2>> cabos;
        int falta = al(0, 4);
        for (int i = 0; i < n * m; i++) {
            if (i % m + 1 < m && al(0, 9) >= falta) cabos.push_back({i, i + 1});
            if (i + m < n * m && al(0, 9) >= falta) cabos.push_back({i, i + m});
        }
        shuffle(all(cabos), rng);
        string ent = to_string(n) + " " + to_string(m) + " "
                   + to_string(sz(cabos)) + " " + to_string(k) + "\n";
        for (int x : c) ent += to_string(x) + " ";
        for (int x : r) ent += to_string(x) + " ";
        vi viz(n * m, 0);
        for (auto [a, b] : cabos) {
            viz[a] |= 1 << b, viz[b] |= 1 << a;
            if (al(0, 1)) swap(a, b);
            for (int x : {a, b})
                ent += to_string(x / m + 1) + " " + to_string(x % m + 1) + " ";
        }
        vi melhor(k + 1, INT_MAX);
        for (int cel = 0; cel < 1 << (n * m); cel++) {
            int vis = ~cel & 1, ult = 0;     // alcançadas a partir do canto
            while (vis != ult) {
                int novo = vis & ~ult;
                ult = vis;
                for (int i = 0; i < n * m; i++)
                    if (novo >> i & 1) vis |= viz[i] & ~cel;
            }
            if (vis >> (n * m - 1) & 1) continue;
            int sc = 0, sr = 0;
            for (int i = 0; i < n * m; i++)
                if (cel >> i & 1) sc += c[i], sr += r[i];
            for (int t = 0; t <= k; t++) melhor[t] = min(melhor[t], sc + t * sr);
        }
        int res = *max_element(all(melhor));
        assert(roda(ent) == to_string(res) + "\n");
        dentro += res > max(melhor[0], melhor[k]);
    }
    assert(dentro > 30);                     // o melhor t no meio
}
