#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    int primos = 0;  // quantidade de primos distintos de n
    for (long long p = 2; p * p <= n; p++) {
        if (n % p != 0) continue;
        primos++;
        while (n % p == 0) n /= p;
    }
    if (n > 1) primos++;  // sobrou um primo maior que a raiz

    // Subconjuntos dos primos, menos o vazio e os de um elemento só.
    cout << (1LL << primos) - 1 - primos << '\n';
}
