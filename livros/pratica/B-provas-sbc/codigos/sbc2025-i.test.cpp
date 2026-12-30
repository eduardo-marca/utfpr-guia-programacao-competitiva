// Contra todos os valores de r1.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-i.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62880);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(2, 6), x = 0, y = 0, r = -1;
        vi d(n - 1);
        string e = to_string(n) + "\n0 0\n";
        for (int& a : d) {
            a = al(1, 9);
            (al(0, 1) ? x : y) += al(0, 1) ? a : -a;
            e += lin(vi{x, y});
        }
        for (int r1 = 1; r1 < d[0]; r1++) {
            int a = r1;
            bool ok = true;
            for (int b : d) ok &= 1 <= a && a < b, a = b - a;
            if (ok && a >= 1) r = r1;
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}
