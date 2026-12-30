// Contra todas as posições do reforço.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-m.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62884);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(1, 8), k = al(1, n), r = 0;
        vi x(n);
        for (int& a : x) a = al(1, 9);
        for (int j = 0; j < n; j++) {
            vi y = x;
            for (int i = j; i >= 0 && i > j - k; i--) y[i] += k - (j - i);
            r = max(r, *min_element(all(y)));
        }
        assert(roda(lin(vi{n, k}) + lin(x)) == to_string(r) + "\n");
    }
}
