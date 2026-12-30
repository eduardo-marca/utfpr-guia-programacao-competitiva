// Problema G: todas as sequências de 1 a 3 com N <= 9 e sequências
// aleatórias com N <= 60 contra a contagem direta; e casos com
// N = 2 * 10^5 em que a resposta tem fórmula.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

void testa(const vector<int>& a) {
    int n = a.size(), total = 0;
    for (int len = 1; 2 * len <= n; len++)
        for (int x = 0; x + 2 * len <= n; x++) {
            int dif = 0;
            for (int i = x; i < x + len; i++) dif += a[i] != a[i + len];
            total += dif == 1;
        }
    string ent = to_string(n) + "\n";
    for (int x : a) ent += to_string(x) + " ";
    assert(roda(ent + "\n") == to_string(total) + "\n");
}

int main() {
    for (int n = 2; n <= 9; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= 3;
        for (int e = 0; e < total; e++) {
            vector<int> a(n);
            for (int i = 0, x = e; i < n; i++, x /= 3) a[i] = x % 3 + 1;
            testa(a);
        }
    }
    // Sequências periódicas com poucas alterações, para ter muitas
    // janelas com 0, 1 e 2 diferenças.
    mt19937 rng(1);
    for (int caso = 0; caso < 10000; caso++) {
        int n = 2 + rng() % 59, periodo = 1 + rng() % 12;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
            a[i] = i < periodo ? 1000000000 - rng() % 3 : a[i - periodo];
        for (int t = rng() % 5; t > 0; t--)
            a[rng() % n] = 1000000000 - rng() % 3;
        testa(a);
    }

    // N = 2 * 10^5: tudo igual e uma única posição q diferente. Nesse caso,
    // servem todos os pares de blocos que contêm q.
    const int n = 200000;
    for (int q : {-1, 0, n / 2, 77777}) {
        long long esperado = 0;
        string ent = to_string(n) + "\n";
        for (int i = 0; i < n; i++) ent += i == q ? "2 " : "1 ";
        for (int len = 1; q >= 0 && 2 * len <= n; len++)
            esperado += max(0, min(n - 2 * len, q) - max(0, q - 2 * len + 1) + 1);
        assert(roda(ent + "\n") == to_string(esperado) + "\n");
    }
}
