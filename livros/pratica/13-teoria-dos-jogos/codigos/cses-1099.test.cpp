// Compara com a busca completa sobre as configurações.
#include "scripts/teste_solucao.hpp"
#include "cses-1099.cpp"
#undef main

int main() {
    assert(roda("3\n3\n0 2 1\n4\n1 1 1 1\n2\n5 3\n") == "first\nsecond\nfirst\n");
    map<vi, bool> memo;
    function<bool(const vi&)> ganha = [&](const vi& a) {
        if (memo.count(a)) return memo[a];
        bool r = false;
        for (int k = 1; k < sz(a) && !r; k++)
            for (int q = 1; q <= a[k] && !r; q++) {
                vi b = a;
                b[k] -= q, b[k - 1] += q;
                if (!ganha(b)) r = true;
            }
        return memo[a] = r;
    };
    mt19937 rng(1099);
    string in, esp;
    int c = 0;
    for (int t = 0; t < 300; t++) {
        int n = rng() % 4 + 1;
        vi a(n);
        in += to_string(n) + "\n";
        for (int& x : a) x = rng() % 3, in += to_string(x) + " ";
        in += "\n", c++;
        esp += ganha(a) ? "first\n" : "second\n";
    }
    assert(roda(to_string(c) + "\n" + in) == esp);
    // exemplo do texto: (0 2 1) — mover as 2 bolas do degrau 2 para o 1
    // deixa só o degrau 3, que não importa: posição perdedora
    assert(!ganha({2, 0, 1}) && ganha({0, 2, 1}));
}
