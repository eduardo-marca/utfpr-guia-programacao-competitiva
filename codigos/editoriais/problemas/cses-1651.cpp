#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<long long> bit;  // árvore de Fenwick das diferenças

// Soma v na posição i.
void soma(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

// Soma das posições 1 a i.
long long prefixo(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    bit.assign(n + 1, 0);
    vector<long long> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int a, b, u;
            cin >> a >> b >> u;
            soma(a, u);       // de a em diante, soma u
            soma(b + 1, -u);  // de b + 1 em diante, desfaz
        } else {
            int k;
            cin >> k;
            cout << x[k] + prefixo(k) << '\n';
        }
    }
}
