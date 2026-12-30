// Compara com a busca completa sobre as configurações (pilhas pequenas).
#include "scripts/teste_solucao.hpp"
#include "cses-1098.cpp"
#undef main

int main() {
    assert(roda("3\n4\n5 7 2 5\n2\n4 1\n3\n4 4 4\n") == "first\nfirst\nsecond\n");
    map<vi, bool> memo;
    function<bool(vi)> ganha = [&](vi a) {
        sort(all(a));
        if (memo.count(a)) return memo[a];
        bool r = false;
        for (int i = 0; i < sz(a) && !r; i++)
            for (int k = 1; k <= 3 && k <= a[i] && !r; k++) {
                vi b = a;
                b[i] -= k;
                if (!ganha(b)) r = true;
            }
        return memo[a] = r;
    };
    mt19937 rng(1098);
    string in, esp;
    int c = 0;
    for (int t = 0; t < 400; t++) {
        int n = rng() % 3 + 1;
        vi a(n);
        in += to_string(n) + "\n";
        for (int& x : a) x = rng() % 9 + 1, in += to_string(x) + " ";
        in += "\n", c++;
        esp += ganha(a) ? "first\n" : "second\n";
    }
    assert(roda(to_string(c) + "\n" + in) == esp);
}
