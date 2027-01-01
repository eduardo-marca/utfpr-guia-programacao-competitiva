#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tam;

int raiz(int v) {
    while (pai[v] != v) v = pai[v] = pai[pai[v]];
    return v;
}

void une(int a, int b) {
    a = raiz(a), b = raiz(b);
    if (a == b) return;
    if (tam[a] < tam[b]) swap(a, b);
    pai[b] = a;  // o menor passa a apontar para o maior
    tam[a] += tam[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    pai.resize(n);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n, 1);

    while (q--) {
        int tipo, u, v;
        cin >> tipo >> u >> v;
        if (tipo == 0) une(u, v);
        else cout << (raiz(u) == raiz(v) ? 1 : 0) << '\n';
    }
}
