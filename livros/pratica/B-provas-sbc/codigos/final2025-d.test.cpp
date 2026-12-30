// Contra a divisão feita dígito a dígito.
#include "scripts/teste_solucao.hpp"
#include "final2025-d.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    const ll MOD = 998244353;
    auto digitos = [](int a, int b) {
        int r = sz(to_string(a / b)), x = a % b, k = 0;
        map<int, int> visto;
        for (; x && !visto.count(x); x = (ll)x * 10 % b) visto[x] = k++;
        return r + k;
    };
    assert(digitos(41, 4) == 4 && digitos(3, 14) == 8);
    assert(digitos(100000, 1) == 6);
    for (int rep = 0; rep < 25; rep++) {
        int n = al(1, 12), lim = rep % 2 ? 100 : 100000;
        vi a(n);
        for (int& x : a) x = al(1, lim);
        if (rep < 5) a[0] = 100000, a[n - 1] = 1;
        ll s = 0;
        for (int x : a) for (int y : a) s += digitos(x, y);
        ll r = stoll(roda(lin(vi{n}) + lin(a)));   // r * n^2 = s
        assert(r * (n * n) % MOD == s % MOD);
    }
}
