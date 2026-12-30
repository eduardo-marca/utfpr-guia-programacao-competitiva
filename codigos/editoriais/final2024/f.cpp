#include <bits/stdc++.h>
using namespace std;

// Final 2024 F (Finding Privacy): K ocupados, vãos internos de 1 ou 2 e
// pontas de 0 ou 1. Cabe se 2K - 1 <= N <= 3K. O(N).
int main() {
    int k, n;
    cin >> k >> n;
    int extra = n - (2 * k - 1);                   // espaços a distribuir
    if (extra < 0 || extra > k + 1) {
        cout << "*\n";
    } else {
        string s;
        if (extra) s += '-', extra--;
        for (int i = 0; i < k; i++) {
            s += 'X';
            if (i + 1 < k) s += '-';
            if (extra) s += '-', extra--;
        }
        cout << s << '\n';
    }
}
