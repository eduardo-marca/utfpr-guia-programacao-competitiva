// Contra todos os trios.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-h.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62879);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 9), k = al(1, 4);
        auto bin = [&](int s) { return bitset<4>(s).to_string().substr(4 - k); };
        vi a(n), c(1 << k, 0);
        string e = lin(vi{n, k}), r;
        for (int& x : a) x = al(0, (1 << k) - 1), e += bin(x) + "\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                for (int l = 0; l < j; l++) c[a[i] | a[j] | a[l]]++;
        e += to_string(1 << k) + "\n";
        for (int s = 0; s < 1 << k; s++)
            e += bin(s) + "\n", r += to_string(c[s]) + "\n";
        assert(roda(e) == r);
    }
}
