// CSES 1651 (Range Update Queries): somar u em x[a..b]; consultar x[k].
// Fenwick sobre as diferenças d[i] = x[i] - x[i-1]: somar em intervalo
// vira dois add, e x[k] é a soma de prefixo de d. O((n + q) log n).
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Fenwick f(n + 1);                   // posição n absorve o b = n
    ll ant = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        f.add(i, x - ant), ant = x;
    }
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int a, b;
            ll u;
            cin >> a >> b >> u;
            f.add(a - 1, u), f.add(b, -u);
        } else {
            int k;
            cin >> k;
            cout << f.soma(k) << '\n';  // d[0] + ... + d[k-1] = x[k-1]
        }
    }
}
