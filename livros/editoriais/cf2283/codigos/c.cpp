#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int k = 0, x = 0;  // OU e XOR de 1..n, sem dobrar nada
        for (int i = 1; i <= n; i++) k |= i, x ^= i;

        // Bits que precisam mudar para o XOR virar 2k. O bit 0 é livre:
        // se a quantidade de bits for ímpar, o alvo passa a ser 2k + 1.
        int dif = x ^ (2 * k);
        if (__builtin_popcount(dif) % 2 == 1) dif ^= 1;

        // Dobrar p = 2^i inverte os bits i e i + 1.
        vector<int> d(n + 1, 0);
        for (int p = 1; p <= n; p *= 2) {
            if (dif & p) {
                d[p] = 1;
                dif ^= p ^ (2 * p);
            }
        }
        for (int i = 1; i <= n; i++) cout << d[i] << " \n"[i == n];
    }
}
