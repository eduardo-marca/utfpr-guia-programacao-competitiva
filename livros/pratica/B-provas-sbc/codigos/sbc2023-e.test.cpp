// Contra a simulação abelha por abelha.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-e.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62814);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 60; rep++) {
        int n = al(1, 6), k = al(1, 40), q = 0;
        vi f(n);
        for (int& x : f) x = al(1, 200);
        string e = lin(vi{n, k}) + lin(f);
        while (k--) {
            int& m = *max_element(all(f));
            q = 0;
            for (int x = m; x; x /= 10) q += x % 10;
            m -= q;
        }
        assert(roda(e) == to_string(q) + "\n");
    }
}
