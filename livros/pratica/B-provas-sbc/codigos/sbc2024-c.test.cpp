// Contra todos os pares de posições.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-c.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62843);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 500; rep++) {
        int n = al(1, 12);
        vi v(n);
        for (int& x : v) x = al(1, 1 + rep % 3);
        ll s = 0, d = n * n;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; max(i, j) + k < n && v[i + k] == v[j + k]; k++) s++;
        ll g = __gcd(s, d);
        assert(roda(to_string(n) + "\n" + lin(v))
               == to_string(s / g) + "/" + to_string(d / g) + "\n");
    }
}
