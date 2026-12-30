#include <bits/stdc++.h>
using namespace std;

// Imprime com 6 casas. No empate exato, a última casa fica par.
void imprime(long double valor) {
    long double x = valor * 1e6L;
    long long inteiro = floorl(x);
    long double resto = x - inteiro;
    if (fabsl(resto - 0.5L) < 1e-7L) inteiro += inteiro % 2;  // empate
    else if (resto > 0.5L) inteiro++;
    printf("%lld.%06lld\n", inteiro / 1000000, inteiro % 1000000);
}

int main() {
    int n, k;
    cin >> n >> k;
    long double esperado = 0;
    for (int v = 1; v <= k; v++) {
        // Chance de todas as crianças ficarem abaixo de v
        long double abaixo = powl((v - 1) / (long double)k, n);
        esperado += 1 - abaixo;  // chance de o máximo ser v ou mais
    }
    imprime(esperado);
}
