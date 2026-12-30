// Contra uma BFS em todas as sequências alcançáveis.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-l.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62852);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 3);
        vi a(n);
        for (int& x : a) x = al(0, 7);
        set<vi> v = {a};
        vector<vi> fila = {a};
        for (int q = 0; q < sz(fila); q++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < i; j++)
                    for (int b = 0; b < 3; b++) {
                        vi t = fila[q];
                        int d = (t[i] ^ t[j]) & (1 << b);
                        t[i] ^= d, t[j] ^= d;
                        if (v.insert(t).second) fila.push_back(t);
                    }
        string r = lin(*v.rbegin());
        r.erase(r.size() - 2, 1);
        assert(roda(to_string(n) + "\n" + lin(a)) == r);
    }
}
