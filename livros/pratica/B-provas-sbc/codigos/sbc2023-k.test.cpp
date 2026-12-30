// Contra a expansão direta das potências.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-k.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

vll expande(const vll& a, ll k) {          // Horner: r = r (x + k) + a_i
    vll r(sz(a), 0);
    for (int i = sz(a) - 1; i >= 0; i--) {
        for (int j = sz(a) - 1; j >= 0; j--)
            r[j] = ((r[j] * k + (j ? r[j - 1] : 0)) % 998244353 + 998244353)
                   % 998244353;
        r[0] = (r[0] + a[i]) % 998244353;
    }
    return r;
}

int main() {
    mt19937 rng(62820);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 100; rep++) {
        int n = al(1, 12), k = al(-100000, 100000);
        vll t(n + 1), p(n + 1);
        for (ll& x : t) x = al(0, 1000000);
        for (ll& x : p) x = al(0, 1000000);
        string e = lin(vi{n, k}) + lin(t) + lin(p);
        t = expande(t, k), p = expande(p, -k);
        for (int i = 0; i <= n; i++) t[i] = (t[i] + p[i]) % 998244353;
        string r = lin(t);
        r.erase(r.size() - 2, 1);
        assert(roda(e) == r);
    }
}
