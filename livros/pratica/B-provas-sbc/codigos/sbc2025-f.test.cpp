// Contra as 2^q execuções possíveis.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-f.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62877);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 4), q = al(1, 9);
        vi x(q);
        for (int& a : x) a = al(1, n);
        vll s(n, 0);
        for (int m = 0; m < 1 << q; m++)
            for (int i = 0, v = 1; i < q; i++) {
                if (m >> i & 1) v = x[i];
                else s[v - 1] += x[i];
            }
        ll inv = 1;
        for (int i = 0; i < q; i++) inv = inv * 500000004 % 1000000007;
        string r;
        for (ll a : s) r += to_string(a % 1000000007 * inv % 1000000007) + "\n";
        assert(roda(lin(vi{n, q}) + lin(x)) == r);
    }
}
