// Contra todas as permutações.
#include "scripts/teste_solucao.hpp"
#include "final2023-k.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int todas = 0;
    for (int rep = 0; rep < 4000; rep++) {
        int k = rng() % 5 + 1, n = rng() % (k * k + 2) + 1;
        vi v(n);
        string e = to_string(n) + " " + to_string(k) + "\n";
        for (int i = 0; i < n; i++) {
            v[i] = rep % 2 ? rng() % k + 1 : i % k + 1;
            if (rep % 4 == 0 && rng() % 8 == 0) v[i] = rng() % k + 1;
            e += to_string(v[i]) + " ";
        }
        auto cabe = [&](const vi& p) {
            int i = 0;
            for (int x : v) if (i < k && p[i] == x) i++;
            return i == k;
        };
        vi p(k);
        iota(all(p), 1);
        bool existe = false;
        do existe |= !cabe(p);
        while (next_permutation(all(p)));
        string s = roda(e);
        todas += !existe;
        assert((s == "*\n") == !existe);
        if (!existe) continue;
        istringstream in(s);
        for (int& x : p) in >> x;
        assert(!cabe(p));
        sort(all(p));
        for (int i = 0; i < k; i++) assert(p[i] == i + 1);
    }
    assert(todas > 300);
}
