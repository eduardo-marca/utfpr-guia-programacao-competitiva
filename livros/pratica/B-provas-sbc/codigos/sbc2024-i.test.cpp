// Contra o MDC com cada comida.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-i.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62849);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 4; rep++) {
        int n = al(1, 20), q = 50;
        vi v(n), x(q);
        for (int& a : v) a = al(1, rep ? 60 : 1000000);
        for (int& a : x) a = al(1, rep ? 60 : 1000000);
        string r;
        for (int a : x) {
            int c = 0;
            for (int b : v) c += __gcd(a, b) == 1;
            r += to_string(1 << c) + "\n";
        }
        assert(roda(lin(vi{n}) + lin(v) + lin(vi{q}) + lin(x)) == r);
    }
}
