#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tam;  // union-find

int acha(int v) {
    while (pai[v] != v) v = pai[v] = pai[pai[v]];
    return v;
}

void junta(int a, int b) {
    a = acha(a);
    b = acha(b);
    if (a == b) return;
    if (tam[a] < tam[b]) swap(a, b);
    pai[b] = a;
    tam[a] += tam[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n + 1, 1);
    while (m--) {
        int k, primeiro = 0;
        cin >> k;
        for (int i = 0; i < k; i++) {
            int v;
            cin >> v;
            if (i == 0) primeiro = v;
            else junta(primeiro, v);
        }
    }
    for (int v = 1; v <= n; v++) cout << tam[acha(v)] << ' ';
    cout << '\n';
}
