// Contra todos os padrões e conjuntos de posições.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-g.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62878);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 12; rep++) {
        int n = al(8, 9), melhor = 99, padrao = 0, alvo = 0;
        string c;
        for (int i = 0; i < n; i++) c += char('0' + (rep ? al(0, 1) : 0));
        for (char x : c) alvo = 2 * alvo + x - '0';
        for (int b = 0; b < 256; b++) {
            vi v;                          // efeito de cada posição
            for (int i = -7; i < n; i++) {
                int d = n - 8 - i;
                v.push_back((d >= 0 ? b << d : b >> -d) & ((1 << n) - 1));
            }
            vi x(1 << sz(v), 0);
            for (int s = 0; s < sz(x); s++) {
                if (s) x[s] = x[s & (s - 1)] ^ v[__builtin_ctz(s)];
                if (x[s] == alvo && __builtin_popcount(s) < melhor)
                    melhor = __builtin_popcount(s), padrao = b;
            }
        }
        assert(roda(to_string(n) + "\n" + c) == bitset<8>(padrao).to_string()
               + " " + to_string(melhor) + "\n");
    }
}
