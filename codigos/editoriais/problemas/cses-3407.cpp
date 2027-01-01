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

    int n, m;
    cin >> n >> m;
    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n + 1, 1);
    vector<array<int, 4>> arestas(m);  // peso, a, b, posição na entrada
    for (int i = 0; i < m; i++) {
        auto& [w, a, b, id] = arestas[i];
        cin >> a >> b >> w;
        id = i;
    }
    sort(arestas.begin(), arestas.end());

    vector<char> serve(m);
    for (int i = 0; i < m;) {
        int j = i;  // [i, j): arestas com o mesmo peso
        while (j < m && arestas[j][0] == arestas[i][0]) j++;
        // Primeiro responde por todas, depois junta todas.
        for (int t = i; t < j; t++)
            serve[arestas[t][3]] = raiz(arestas[t][1]) != raiz(arestas[t][2]);
        for (int t = i; t < j; t++) une(arestas[t][1], arestas[t][2]);
        i = j;
    }
    for (char s : serve) cout << (s ? "YES" : "NO") << '\n';
}
