// Compara com a busca completa (todas as escolhas de subconjunto).
#include "scripts/teste_solucao.hpp"
#include "cses-2208.cpp"
#undef main

int main() {
    assert(roda("3\n3\n1 2 3\n2\n2 2\n4\n5 5 4 5\n") == "first\nsecond\nfirst\n");
    map<vi, bool> memo;
    function<bool(vi)> ganha = [&](vi a) {
        sort(all(a));
        if (memo.count(a)) return memo[a];
        int n = sz(a);
        bool r = false;
        for (int s = 1; s < (1 << n) && !r; s++) {
            vi b = a;
            bool ok = true;
            for (int i = 0; i < n; i++)
                if (s >> i & 1) ok &= b[i] > 0, b[i]--;
            if (ok && !ganha(b)) r = true;
        }
        return memo[a] = r;
    };
    mt19937 rng(2208);
    string in, esp;
    int c = 0;
    for (int t = 0; t < 400; t++) {
        int n = rng() % 4 + 1;
        vi a(n);
        in += to_string(n) + "\n";
        for (int& x : a) x = rng() % 5 + 1, in += to_string(x) + " ";
        in += "\n", c++;
        esp += ganha(a) ? "first\n" : "second\n";
    }
    assert(roda(to_string(c) + "\n" + in) == esp);
}
