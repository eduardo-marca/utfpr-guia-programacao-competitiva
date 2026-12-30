// Compara com a busca completa (pilhas pequenas).
#include "scripts/teste_solucao.hpp"
#include "cses-1730.cpp"
#undef main

int main() {
    assert(roda("3\n4\n5 7 2 5\n2\n4 1\n3\n3 5 6\n") == "first\nfirst\nsecond\n");
    map<vi, bool> memo;
    function<bool(vi)> ganha = [&](vi a) {
        sort(all(a));
        if (memo.count(a)) return memo[a];
        bool r = false;
        for (int i = 0; i < sz(a) && !r; i++)
            for (int k = 1; k <= a[i] && !r; k++) {
                vi b = a;
                b[i] -= k;
                if (!ganha(b)) r = true;
            }
        return memo[a] = r;
    };
    string in, esp;
    int c = 0;
    for (int a = 1; a <= 6; a++)
        for (int b = 1; b <= 6; b++)
            for (int d = 1; d <= 6; d++) {
                in += "3\n" + to_string(a) + " " + to_string(b) + " " +
                      to_string(d) + "\n", c++;
                esp += ganha({a, b, d}) ? "first\n" : "second\n";
            }
    assert(roda(to_string(c) + "\n" + in) == esp);
}
