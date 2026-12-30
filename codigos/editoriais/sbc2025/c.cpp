#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// SBC 2025 C (Collatz polynomial): simulação com o polinômio nos bits
// de um inteiro. O(passos).
int main() {
    int n, r = 0;
    ll p = 0;
    cin >> n;
    for (int i = 0; i <= n; i++) {
        int b;
        cin >> b;
        p = 2 * p + b;
    }
    for (; p != 1; r++) {
        if (p & 1) p = p ^ (p << 1) ^ 1;   // (x + 1) p + 1, módulo 2
        else p >>= 1;                      // p / x
    }
    cout << r << '\n';
}
