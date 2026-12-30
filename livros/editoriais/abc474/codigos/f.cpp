#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // Se todos terminam iguais a T, a operação i é feita x_i vezes, com
    // x_i = c[i] * T - d[i].
    vector<long long> c(n + 1), d(n + 1);
    long long lo = 1, hi = LLONG_MAX;  // valores de T ainda possíveis
    bool ok = true;
    for (int i = n; i >= 1; i--) {
        c[i] = 1;
        d[i] = a[i];
        for (int m = 2 * i; m <= n; m += i) {
            c[i] -= c[m];
            d[i] -= d[m];
        }
        // Condição x_i >= 0, ou seja, c[i] * T >= d[i].
        if (c[i] > 0) {
            if (d[i] > 0) lo = max(lo, (d[i] + c[i] - 1) / c[i]);
        } else if (c[i] < 0) {
            hi = min(hi, -d[i] / -c[i]);
        } else if (d[i] > 0) {
            ok = false;
        }
    }

    // Toda operação soma 1 a A_1: o total de operações é T - A_1.
    cout << (ok && lo <= hi ? lo - a[1] : -1) << '\n';
}
