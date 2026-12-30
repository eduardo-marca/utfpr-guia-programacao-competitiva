// Contra todas as divisões em dias.
#include "scripts/teste_solucao.hpp"
#include "final2025-h.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(1, 8), r = 0;
        vi a(n);
        for (int& x : a) x = al(1, 6);
        for (int m = 0; m < 1 << (n - 1); m++) {   // bit i: corta depois de i
            int ant = 0, mx = 0, dias = 0;
            bool ok = true;
            for (int i = 0; i < n; i++) {
                mx = max(mx, a[i]);
                if (i == n - 1 || (m >> i & 1))
                    ok &= mx > ant, ant = mx, mx = 0, dias++;
            }
            if (ok) r = max(r, dias);
        }
        assert(roda(lin(vi{n}) + lin(a)) == to_string(r) + "\n");
    }
}
