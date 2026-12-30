// Problema F: contra o relaxamento repetido de todas as arestas, com as
// pontuações guardadas como texto; depois, um caminho com N máximo e um
// caso em que muitos vértices empatam.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 4000; caso++) {
        int n = caso % 4 ? rng() % 7 + 2 : rng() % 30 + 2;
        int m = n - 1 + rng() % (2 * n), digitos = rng() % 9 + 1;
        vector<array<int, 3>> ar;
        for (int v = 2; v <= n; v++) {  // garante que todos são alcançáveis
            int pai = caso % 3 ? rng() % (v - 1) + 1 : v - 1;
            ar.push_back({pai, v, int(rng() % digitos) + 1});
        }
        while ((int)ar.size() < m)
            ar.push_back({int(rng() % n) + 1, int(rng() % n) + 1,
                          int(rng() % digitos) + 1});
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (auto [a, b, c] : ar)
            e += to_string(a) + " " + to_string(b) + " " + to_string(c) + "\n";

        vector<string> d(n + 1, string(100, '9'));
        d[1] = "";
        for (bool mudou = true; mudou;) {
            mudou = false;
            for (auto [a, b, c] : ar) {
                string s = d[a] + char('0' + c);
                if (pair(s.size(), s) < pair(d[b].size(), d[b]))
                    d[b] = s, mudou = true;
            }
        }
        string certo;
        for (int v = 2; v <= n; v++) {
            ll r = 0;
            for (char ch : d[v]) r = (r * 10 + ch - '0') % MOD;
            certo += to_string(r) + "\n";
        }
        assert(roda(e) == certo);
    }

    string e = "200000 199999\n", certo;
    ll r = 0;
    for (int v = 2; v <= 200000; v++) {
        e += to_string(v - 1) + " " + to_string(v) + " 9\n";
        r = (r * 10 + 9) % MOD;
        certo += to_string(r) + "\n";
    }
    assert(roda(e) == certo);

    // 1 -> v com dígito 1 para v até 100000, e v -> v + 99999 com dígito 9,
    // menos o último, que leva ao mesmo destino do primeiro com dígito 2.
    e = "199998 199998\n", certo = "";
    for (int v = 2; v <= 100000; v++) e += "1 " + to_string(v) + " 1\n";
    for (int v = 2; v < 100000; v++)
        e += to_string(v) + " " + to_string(v + 99999) + " 9\n";
    e += "100000 100001 2\n";
    for (int v = 2; v <= 199998; v++)
        certo += v <= 100000 ? "1\n" : v == 100001 ? "12\n" : "19\n";
    assert(roda(e) == certo);
}
