#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 1), p(n + 1);  // p[i]: posição após i movimentos
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        p[i] = p[i - 1] + a[i];
    }

    // Mínimo e máximo das posições p[i..n]
    vector<long long> smin(p), smax(p);
    for (int i = n - 1; i >= 0; i--) {
        smin[i] = min(p[i], smin[i + 1]);
        smax[i] = max(p[i], smax[i + 1]);
    }

    long long melhor = smax[0] - smin[0];  // sem inverter nada
    long long pmin = 0, pmax = 0;          // extremos de p[0..i-1]
    for (int i = 1; i <= n; i++) {
        // Inverter a[i] desloca p[i..n] em -2 * a[i].
        long long lo = min(pmin, smin[i] - 2 * a[i]);
        long long hi = max(pmax, smax[i] - 2 * a[i]);
        melhor = max(melhor, hi - lo);
        pmin = min(pmin, p[i]);
        pmax = max(pmax, p[i]);
    }
    cout << melhor + 1 << '\n';  // de lo a hi há hi - lo + 1 inteiros
}
