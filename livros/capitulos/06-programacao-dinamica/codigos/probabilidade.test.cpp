#include "probabilidade.cpp"
int main() {
    for (int n = 1; n <= 10; n++) {
        auto p = soma_dados(n);
        ld tot = 0;
        for (ld x : p) tot += x;
        assert(fabsl(tot - 1) < 1e-12);
        // força bruta para n pequeno
        if (n <= 4) {
            vector<ld> q(6 * n + 1, 0);
            int casos = 1;
            for (int i = 0; i < n; i++) casos *= 6;
            for (int c = 0; c < casos; c++) {
                int s = 0, x = c;
                for (int i = 0; i < n; i++) s += x % 6 + 1, x /= 6;
                q[s] += 1.0L / casos;
            }
            for (int s = 0; s <= 6 * n; s++) assert(fabsl(p[s] - q[s]) < 1e-12);
        }
    }
    assert(fabsl(soma_dados(2)[7] - 6.0L / 36) < 1e-15);
    assert(fabsl(colecionador(1) - 1) < 1e-15);
    assert(fabsl(colecionador(2) - 3) < 1e-15);
    assert(fabsl(colecionador(6) - 14.7L) < 1e-12);
    // passos_esperados: E = n b / a, então E * a == n * b (mod P)
    const ll P = 998244353;
    for (int n = 0; n < 50; n++)
        for (ll a = 1; a <= 5; a++)
            for (ll b = a; b <= 7; b++)
                assert(passos_esperados(n, a, b, P) * a % P == n * b % P);
    // simulação de Monte Carlo grosseira não é necessária: a fórmula é exata
}
