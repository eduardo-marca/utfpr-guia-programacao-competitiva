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
    int n;
    cin >> n;
    vector<int> r(n);
    for (int& v : r) cin >> v;

    long double esperado = 0;
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++) {
            int casos = 0;  // pares de valores com x_a > x_b
            for (int x = 1; x <= r[a]; x++) casos += min(x - 1, r[b]);
            esperado += casos / (long double)(r[a] * r[b]);
        }
    imprime(esperado);
}
