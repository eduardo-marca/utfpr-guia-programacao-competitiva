// Compara com o cálculo direto (b^c pequeno, calculado exatamente).
#include "scripts/teste_solucao.hpp"
#include "cses-1712.cpp"
#undef main

int main() {
    assert(roda("3\n3 7 1\n15 2 2\n3 4 5\n") == "2187\n50625\n763327764\n");
    const ll P = 1000000007;
    string in, esp;
    int cnt = 0;
    for (ll a : {0LL, 1LL, 2LL, 7LL, 1000000000LL})
        for (ll b = 0; b <= 6; b++)
            for (ll c = 0; c <= 6; c++) {
                ll e = 1;
                for (int i = 0; i < c; i++) e *= b;      // até 6^6
                ll r = 1 % P, x = a % P;
                for (ll i = 0; i < e; i++) r = r * x % P;
                in += to_string(a) + " " + to_string(b) + " " + to_string(c) + "\n";
                esp += to_string(r) + "\n", cnt++;
            }
    assert(roda(to_string(cnt) + "\n" + in) == esp);
    // o erro do texto: reduzir o expoente módulo p (e não p - 1)
    assert(pot(2, pot(3, 20, P), P) != pot(2, pot(3, 20, P - 1), P));
    // e o caso a = 0: com b = 0, c = 5, o expoente é 0 (resposta 1), mas
    // com b = 1000000006 = p - 1, c = 1, ele é p - 1, e não 0
    assert(roda("2\n0 0 5\n0 1000000006 1\n") == "1\n0\n");
}
