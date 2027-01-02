#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Valor de uma escolha de arestas e quantos vértices de grau ímpar ela tem.
// "Maior" é ter mais valor e, no empate, menos ímpares.
struct Estado {
    ll valor;
    int impares;
    Estado operator+(const Estado& o) const {
        return {valor + o.valor, impares + o.impares};
    }
    bool operator<(const Estado& o) const {
        if (valor != o.valor) return valor < o.valor;
        return impares > o.impares;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<vector<pair<int, ll>>> adj(n);
        ll total = 0;
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            ll c;
            cin >> a >> b >> c;
            a--, b--;
            adj[a].push_back({b, c});
            adj[b].push_back({a, c});
            total += c;
        }

        // Ordem de BFS: cada pai aparece antes dos filhos.
        vector<int> ordem = {0}, pai(n, -1);
        vector<ll> sobe(n, 0);  // comprimento da aresta até o pai
        for (int i = 0; i < n; i++) {
            int v = ordem[i];
            for (auto [u, c] : adj[v])
                if (u != pai[v]) {
                    pai[u] = v;
                    sobe[u] = c;
                    ordem.push_back(u);
                }
        }

        // Máximo de 2 * (comprimento) - lambda * (vértices ímpares).
        vector<Estado> par(n), impar(n);
        auto melhor = [&](ll lambda) {
            const Estado multa = {-lambda, 1};
            // par[v], impar[v]: melhor valor abaixo de v, pela paridade do
            // número de arestas escolhidas entre v e os seus filhos
            fill(par.begin(), par.end(), Estado{0, 0});
            fill(impar.begin(), impar.end(), Estado{(ll)-1e18, 0});
            for (int i = n - 1; i > 0; i--) {
                int v = ordem[i], p = pai[v];
                Estado sem = max(par[v], impar[v] + multa);
                Estado com = max(impar[v], par[v] + multa) +
                             Estado{2 * sobe[v], 0};
                Estado novo_par = max(par[p] + sem, impar[p] + com);
                impar[p] = max(par[p] + com, impar[p] + sem);
                par[p] = novo_par;
            }
            return max(par[0], impar[0] + multa);
        };

        // Menor lambda em que bastam 2k vértices ímpares.
        ll lo = 0, hi = total;
        while (lo < hi) {
            ll m = (lo + hi) / 2;
            if (melhor(m).impares <= 2 * k) hi = m;
            else lo = m + 1;
        }
        cout << melhor(lo).valor / 2 + lo * k << '\n';
    }
}
