// Problema G: contra a simulação direta. Para t enorme, a simulação guarda
// os estados já vistos e usa o ciclo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 1500; caso++) {
        int n = rng() % 7 + 1, dens = rng() % 4 + 1;
        vector<vector<int>> entra(n);
        int m = 0;
        string ks, ar;
        for (int v = 0; v < n; v++) {
            for (int u = 0; u < n; u++)
                if ((int)(rng() % 5) < dens) entra[v].push_back(u);
            if (entra[v].empty()) entra[v].push_back(rng() % n);
            m += entra[v].size();
            for (int u : entra[v])
                ar += to_string(u + 1) + " " + to_string(v + 1) + "\n";
        }
        vector<int> k(n);
        for (int v = 0; v < n; v++) {
            k[v] = rng() % entra[v].size() + 1;
            ks += to_string(k[v]) + " ";
        }
        const int q = 20;
        string e = to_string(n) + " " + to_string(m) + " " + to_string(q) +
                   "\n" + ks + "\n" + ar, certo;
        for (int c = 0; c < q; c++) {
            ll t = c % 2 ? rng() % 12
                         : (ll)(((unsigned long long)rng() << 32 | rng()) %
                                1000000000000000001ULL);
            vector<int> a(n);
            int teto = c % 3 ? 1000000000 : 3;  // com e sem empates
            for (int& x : a) x = rng() % teto + 1;
            e += to_string(t);
            for (int x : a) e += " " + to_string(x);
            e += "\n";

            map<vector<int>, int> visto;
            vector<vector<int>> estados;
            while (!visto.count(a) && (ll)estados.size() <= t) {
                visto[a] = estados.size();
                estados.push_back(a);
                vector<int> b(n);
                for (int v = 0; v < n; v++) {
                    vector<int> w;
                    for (int u : entra[v]) w.push_back(a[u]);
                    sort(w.begin(), w.end());
                    b[v] = w[k[v] - 1];
                }
                a = b;
            }
            ll i = t;
            if (i >= (ll)estados.size()) {
                ll ini = visto[a], per = estados.size() - ini;
                i = ini + (t - ini) % per;
            }
            for (int v = 0; v < n; v++)
                certo += to_string(estados[i][v]) + " \n"[v == n - 1];
        }
        assert(roda(e) == certo);
    }
}
