// Problema C: casos aleatórios contra a soma refeita a cada dia, e um
// caso grande com resposta conhecida.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937_64 rng(1);
    for (int caso = 0; caso < 30000; caso++) {
        int n = 1 + rng() % 12, m = 1 + rng() % n;
        long long maior = caso % 2 ? 1000000000 : 6;
        long long k = 1 + rng() % (maior * 3);
        string ent = to_string(n) + " " + to_string(m) + " " + to_string(k) +
                     "\n", esperado;
        vector<long long> comido(n, 0);
        for (int i = 0; i < n; i++) {
            long long a = 1 + rng() % maior, soma = a;
            ent += to_string(a) + " ";
            for (int d = max(0, i - m + 1); d < i; d++) soma += comido[d];
            if (soma <= k) comido[i] = a;
            esperado += soma <= k ? "Yes\n" : "No\n";
        }
        assert(roda(ent + "\n") == esperado);
    }
    // Todos os A iguais a 10^9 e K = m/2 * 10^9: em cada bloco de m dias,
    // ele come nos m/2 primeiros. A soma chega a 5 * 10^13.
    const int n = 200000, m = 100000;
    string ent = to_string(n) + " " + to_string(m) + " " +
                 to_string(m / 2 * 1000000000LL) + "\n", esperado;
    for (int i = 0; i < n; i++) {
        ent += "1000000000 ";
        esperado += i % m < m / 2 ? "Yes\n" : "No\n";
    }
    assert(roda(ent + "\n") == esperado);
}
