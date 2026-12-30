// Problema D: contra uma BFS em todos os movimentos possíveis, em passos de
// tamanho 1 (cada pessoa anda -1, 0 ou +1). Duas pessoas que trocam de
// lugar no mesmo passo também se encontram.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int simula(const vector<int>& x, int k, int lim) {
    int n = x.size(), combos = 1;
    for (int i = 0; i < n; i++) combos *= 3;
    // Estado: posições em base lim + 1 e o conjunto de zumbis.
    auto codifica = [&](const vector<int>& p, int z) {
        int c = 0;
        for (int v : p) c = c * (lim + 1) + v;
        return c << n | z;
    };
    set<int> visto{codifica(x, 1 << k)};
    vector<pair<vector<int>, int>> atual{{x, 1 << k}};
    for (int t = 0;; t++) {
        vector<pair<vector<int>, int>> prox;
        for (auto& [p, z] : atual) {
            if (z == (1 << n) - 1) return t;
            for (int c = 0; c < combos; c++) {
                vector<int> q = p;
                bool ok = true;
                for (int i = 0, d = c; i < n; i++, d /= 3) {
                    q[i] += d % 3 - 1;
                    ok = ok && 0 <= q[i] && q[i] <= lim;
                }
                if (!ok) continue;
                int nz = z;
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        if ((z >> i & 1) &&
                            (q[i] == q[j] || (q[i] == p[j] && q[j] == p[i])))
                            nz |= 1 << j;
                if (visto.insert(codifica(q, nz)).second)
                    prox.push_back({q, nz});
            }
        }
        atual = prox;
    }
}

int main() {
    int configs = 0;
    auto testa = [&](int lim, int max_n) {
        for (int m = 1; m < 1 << (lim / 2 + 1); m++) {
            vector<int> x;
            for (int i = 0; 2 * i <= lim; i++)
                if (m >> i & 1) x.push_back(2 * i);
            int n = x.size();
            if (n > max_n || x[0] != 0) continue;
            string e = to_string(n) + "\n", s;
            for (int v : x) e += to_string(v) + " ";
            for (int k = 0; k < n; k++)
                s += to_string(simula(x, k, lim)) + "\n";
            assert(roda(e + "\n") == s);
            configs++;
        }
    };
    testa(12, 3);
    testa(8, 4);
    cerr << configs << " configurações\n";

    // Tamanho máximo: pontos igualmente espaçados.
    int n = 200000;
    string e = to_string(n) + "\n", s;
    for (int i = 0; i < n; i++) e += to_string(5000 * i) + " ";
    for (int k = 0; k < n; k++) {
        long long l = k, r = n - 1 - k;
        long long passos = l == 0 || r == 0
                               ? n - 1
                               : min(max(r, l + 1), max(l, r + 1));
        s += to_string(2500 * passos) + "\n";
    }
    assert(roda(e + "\n") == s);
}
