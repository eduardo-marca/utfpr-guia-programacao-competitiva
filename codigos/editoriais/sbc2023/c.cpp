#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2023 C (Caminhada na Montanha): LIS do caminho da raiz a cada
// vértice, desfazendo a única troca de cada um na volta. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        adj[i].push_back(p - 1);
        adj[p - 1].push_back(i);
    }
    vi v(n), lis(n), fim;              // fim[k]: menor fim com k + 1 fotos
    for (int& x : v) cin >> x;
    // DFS sem recursão: (vértice, pai) na entrada; na saída, desfaz
    struct Item { int u, pai, pos, antigo; bool saida; };
    vector<Item> pilha = {{0, -1, 0, 0, false}};
    while (!pilha.empty()) {
        Item it = pilha.back();
        pilha.pop_back();
        if (it.saida) {
            if (it.antigo == 0) fim.pop_back();
            else fim[it.pos] = it.antigo;
            continue;
        }
        int u = it.u;
        int pos = lower_bound(all(fim), v[u]) - fim.begin(), antigo = 0;
        if (pos == sz(fim)) fim.push_back(v[u]);
        else antigo = fim[pos], fim[pos] = v[u];
        lis[u] = sz(fim);
        pilha.push_back({u, it.pai, pos, antigo, true});
        for (int w : adj[u])
            if (w != it.pai) pilha.push_back({w, u, 0, 0, false});
    }
    for (int i = 1; i < n; i++) cout << lis[i] << " \n"[i == n - 1];
}
