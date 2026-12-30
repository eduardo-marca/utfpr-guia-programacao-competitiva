#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// SBC 2026 H (Semáforos): no vetor de diferenças, cada dispositivo troca
// os pontos L e R+1. Dá para zerar se cada componente tem um número par
// de pontos em 1. O((N + M) alfa(N)).

// Union-Find (DSU): conjuntos disjuntos com união e busca do representante.
// Compressão de caminho + união por tamanho: O(alfa(n)) amortizado por
// operação (praticamente constante). Elementos 0..n-1.
struct DSU {
    vi pai, tam;
    int componentes;
    DSU(int n) : pai(n), tam(n, 1), componentes(n) {
        iota(all(pai), 0);
    }
    int find(int x) {               // representante do conjunto de x
        return pai[x] == x ? x : pai[x] = find(pai[x]);
    }
    bool unir(int a, int b) {       // false se já estavam juntos
        a = find(a), b = find(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) swap(a, b);
        pai[b] = a;                 // a árvore menor fica embaixo
        tam[a] += tam[b];
        componentes--;
        return true;
    }
    bool mesmo(int a, int b) { return find(a) == find(b); }
    int tamanho(int x) { return tam[find(x)]; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vi v(n + 2, 0), par(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> v[i];
    DSU d(n + 2);
    while (m--) {
        int l, r;
        cin >> l >> r;
        d.unir(l, r + 1);
    }
    for (int i = 1; i <= n + 1; i++) par[d.find(i)] ^= v[i] ^ v[i - 1];
    cout << (count(all(par), 1) ? "NO" : "YES") << '\n';
}
