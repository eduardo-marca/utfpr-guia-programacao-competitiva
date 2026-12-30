// Contra todos os subconjuntos de voos removidos.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-m.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62822);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        const int n = 4;
        vector<vi> c(n, vi(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++) c[i][j] = c[j][i] = al(1, 4);
        int r = -1;
        for (int s = 0; s < 64; s++) {
            auto d = c;
            for (int i = 0, b = 0; i < n; i++)
                for (int j = 0; j < i; j++, b++)
                    if (s >> b & 1) d[i][j] = d[j][i] = 1000;
            for (int k = 0; k < n; k++)
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            if (d == c) r = max(r, __builtin_popcount(s));
        }
        string e = "4\n";
        for (auto& l : c) e += lin(l);
        assert(roda(e) == to_string(r) + "\n");
    }
}
