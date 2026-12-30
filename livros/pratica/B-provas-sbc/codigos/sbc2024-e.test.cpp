// Gira uma matriz crescente e confere quantas rotações faltam.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-e.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62845);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(2, 5), k = al(0, 3);
        vector<vi> a(n, vi(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                a[i][j] = max(i ? a[i - 1][j] : 0, j ? a[i][j - 1] : 0) + al(1, 9);
        for (int v = 0; v < (4 - k) % 4; v++) {    // anti-horário
            auto b = a;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) b[n - 1 - j][i] = a[i][j];
            a = b;
        }
        string e = to_string(n) + "\n";
        for (auto& l : a) e += lin(l);
        assert(roda(e) == to_string(k) + "\n");
    }
}
