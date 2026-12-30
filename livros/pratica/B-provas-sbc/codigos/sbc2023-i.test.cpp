// Contra todos os subvetores.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-i.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62818);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 12), r = 0;
        vi b(n);
        for (int& x : b) x = al(0, 1);
        for (int i = 0; i < n; i++)
            for (int j = i, s = 0; j < n; j++) s += b[j], r += s % 2;
        assert(roda(to_string(n) + "\n" + lin(b)) == to_string(r) + "\n");
    }
}
