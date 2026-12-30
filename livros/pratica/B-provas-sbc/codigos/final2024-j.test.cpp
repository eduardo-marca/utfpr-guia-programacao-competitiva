// Contra a contagem de trechos unitários, com o ângulo de 45 graus.
#include "scripts/teste_solucao.hpp"
#include "final2024-j.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(fabs(stod(roda("60 3\n50 150\n0 100\n100 200\n")) - 215.47) < 0.01);
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(1, 8), r = 0;
        set<int> xs;
        while (sz(xs) < n) xs.insert(al(0, 60));
        vi luz(200, 0);
        string e = lin(vi{45, n});
        for (int x : xs) {
            int h = al(1, 20);
            e += lin(vi{x, h});
            for (int i = x; i < x + h; i++) luz[i] = 1;
        }
        for (int l : luz) r += l;
        assert(fabs(stod(roda(e)) - r) < 1e-4);
    }
}
