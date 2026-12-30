// Verifica a ordem; a existência, por todas as ordens.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-k.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

bool empata(const vi& a) {
    int x = 0, y = 0;
    for (int v : a) (x <= y ? x : y) += v;
    return x == y;
}

int main() {
    mt19937 rng(62851);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 500; rep++) {
        int n = al(1, 6);
        vi a(n);
        for (int& x : a) x = al(1, 7);
        sort(all(a));
        string r = roda(to_string(n) + "\n" + lin(a));
        vi b = a;
        bool existe = false;
        do existe |= empata(b); while (next_permutation(all(b)));
        assert((r == "-1\n") == !existe);
        if (!existe) continue;
        istringstream in(r);
        for (int& x : b) in >> x;
        assert(empata(b));
        sort(all(b));
        assert(a == b);
    }
}
