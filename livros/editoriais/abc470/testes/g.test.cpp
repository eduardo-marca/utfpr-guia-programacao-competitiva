// Problema G: todas as sequências com N <= 6 e casos aleatórios com
// N <= 50 contra o cálculo direto, e casos com N = 3 * 10^5 em que a
// resposta tem fórmula.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

string entrada(const vector<int>& a) {
    string ent = to_string(a.size()) + "\n";
    for (int x : a) ent += to_string(x) + " ";
    return ent + "\n";
}

void testa(const vector<int>& a) {
    int n = a.size();
    long long total = 0;
    for (int l = 0; l < n; l++) {
        set<int> s;
        for (int r = l; r < n; r++) {
            s.insert(a[r]);
            int mex = 0;
            while (s.count(mex)) mex++;
            total += mex;
        }
    }
    assert(roda(entrada(a)) == to_string(total) + "\n");
}

int main() {
    for (int n = 1; n <= 6; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= n + 1;
        for (int e = 0; e < total; e++) {
            vector<int> a(n);
            for (int i = 0, x = e; i < n; i++, x /= n + 1) a[i] = x % (n + 1);
            testa(a);
        }
    }
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 50 + 1, maximo = rng() % min(n, 12) + 1;
        vector<int> a(n);
        for (int& x : a) x = rng() % (maximo + 1);
        testa(a);
    }

    const long long n = 300000;
    vector<int> a(n);
    // 0, 1, ..., N-1: só os intervalos que começam no 0 têm mex positivo.
    iota(a.begin(), a.end(), 0);
    assert(roda(entrada(a)) == to_string(n * (n + 1) / 2) + "\n");
    // N-1, ..., 1, 0: idem, com os que terminam no 0.
    reverse(a.begin(), a.end());
    assert(roda(entrada(a)) == to_string(n * (n + 1) / 2) + "\n");
    // Período k: um intervalo de tamanho t >= k tem mex k. Com t < k, o mex
    // é positivo só se há um 0 no intervalo, e aí é o tamanho do trecho
    // 0, 1, ... que começa nesse 0.
    const int k = 500;
    for (int i = 0; i < n; i++) a[i] = i % k;
    long long esperado = 0;
    for (int l = 0; l < n; l++) {
        long long fim = min<long long>(n, l + k - 1);  // r < fim: t < k
        int zero = (l + k - 1) / k * k;                // primeiro 0 em r >= l
        for (long long r = zero; r < fim; r++) esperado += r - zero + 1;
        esperado += (n - fim) * k;
    }
    assert(roda(entrada(a)) == to_string(esperado) + "\n");
}
