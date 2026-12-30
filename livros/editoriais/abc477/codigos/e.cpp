#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n), d(n);
    for (auto& x : a) cin >> x;  // a[i]: aresta entre i e i + 1 (circular)
    for (auto& x : d) cin >> x;  // d[i] começa como a aresta até o centro

    // d[i] passa a ser a menor distância de i até o centro. Duas voltas em
    // cada sentido bastam para que o valor de um vértice alcance os outros.
    for (int k = 0; k < 2 * n; k++) {
        int i = k % n, j = (i + 1) % n;
        d[j] = min(d[j], d[i] + a[i]);
    }
    for (int k = 2 * n - 1; k >= 0; k--) {
        int i = k % n, j = (i + 1) % n;
        d[i] = min(d[i], d[j] + a[i]);
    }

    // pre[i]: distância de 0 até i andando pela borda no sentido crescente.
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];

    while (q--) {
        int s, t;
        cin >> s >> t;
        s--, t--;
        if (t == n) {  // o destino é o centro
            cout << d[s] << '\n';
            continue;
        }
        long long arco = pre[t] - pre[s];
        cout << min({arco, pre[n] - arco, d[s] + d[t]}) << '\n';
    }
}
