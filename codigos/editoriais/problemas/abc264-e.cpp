#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tam;

int acha(int v) { return pai[v] == v ? v : pai[v] = acha(pai[v]); }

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

    int n, m, e;
    cin >> n >> m >> e;
    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n + 1, 1);
    vector<int> u(e), v(e);
    for (int i = 0; i < e; i++) {
        cin >> u[i] >> v[i];
        if (u[i] > n) u[i] = 0;  // todas as usinas viram o vértice 0
        if (v[i] > n) v[i] = 0;
    }
    int q;
    cin >> q;
    vector<int> x(q), resposta(q);
    vector<bool> quebra(e);
    for (int& a : x) {
        cin >> a;
        a--;
        quebra[a] = true;
    }
    for (int i = 0; i < e; i++) {
        if (!quebra[i]) junta(u[i], v[i]);
    }
    for (int i = q - 1; i >= 0; i--) {  // do último evento ao primeiro
        resposta[i] = tam[acha(0)] - 1;  // sem contar a usina
        junta(u[x[i]], v[x[i]]);         // desfaz a quebra
    }
    for (int a : resposta) cout << a << '\n';
}
