#include <bits/stdc++.h>
using namespace std;

// Menor n em que n! tem pelo menos e fatores p.
long long menor(long long p, int e) {
    long long n = 0;
    while (e > 0) {
        n += p;  // só os múltiplos de p trazem fatores p
        for (long long x = n; x % p == 0; x /= p) e--;
    }
    return n;
}

int main() {
    long long k;
    cin >> k;
    long long resposta = 1;
    for (long long p = 2; p * p <= k; p++) {
        int e = 0;
        while (k % p == 0) {
            k /= p;
            e++;
        }
        if (e > 0) resposta = max(resposta, menor(p, e));
    }
    if (k > 1) resposta = max(resposta, k);  // sobrou um primo
    cout << resposta << '\n';
}
