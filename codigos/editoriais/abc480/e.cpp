#include <bits/stdc++.h>
using namespace std;

// Diz se a * (a + d) * ... * (a + (tam - 1) d) <= n.
bool cabe(long long a, long long d, int tam, long long n) {
    __int128 produto = 1;
    for (int i = 0; i < tam; i++) {
        produto *= a + i * d;
        if (produto > n) return false;  // para antes de estourar
    }
    return true;
}

int main() {
    long long n, total = 0;
    cin >> n;
    // Com a = d = 1 o produto é tam!, o menor possível para este tamanho.
    for (int tam = 3; cabe(1, 1, tam, n); tam++) {
        // Maior razão que serve para o primeiro termo atual. Ela nunca
        // aumenta com a. No começo, 2 d^2 < n <= 10^18 limita d a 10^9.
        long long d = 1000000000;
        for (long long a = 1;; a++) {
            long long lo = 0, hi = d;
            while (lo < hi) {
                long long meio = (lo + hi + 1) / 2;
                if (cabe(a, meio, tam, n)) lo = meio;
                else hi = meio - 1;
            }
            d = lo;
            if (d == 0) break;  // nem a razão 1 serve: nenhum a maior serve
            total += d;         // servem as razões 1, 2, ..., d
        }
    }
    cout << total << '\n';
}
