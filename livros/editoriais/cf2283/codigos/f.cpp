#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Fenwick tree: soma em um ponto e soma de prefixo, com índices de 1 a n.
struct Bit {
    vector<int> b;
    Bit(int n) : b(n + 1, 0) {}
    void soma(int i, int x) {
        for (; i < (int)b.size(); i += i & -i) b[i] += x;
    }
    int prefixo(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += b[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> l(n + 1), r(n + 1);
        vector<vector<int>> consultas(n + 1);  // vértices i, agrupados por r[i]
        for (int i = 2; i <= n; i++) {
            cin >> l[i] >> r[i];
            consultas[r[i]].push_back(i);
        }

        // "Livre": vértice que ainda não tem aresta para ninguém <= v.
        Bit livres(n);
        for (int j = 1; j <= n; j++) livres.soma(j, 1);
        // prox[j]: DSU que leva ao primeiro livre >= j (n + 1 se não há).
        vector<int> prox(n + 2);
        iota(prox.begin(), prox.end(), 0);
        auto acha = [&](int j) {
            while (prox[j] != j) j = prox[j] = prox[prox[j]];
            return j;
        };

        ll total = 0;
        for (int v = 1; v <= n; v++) {
            // As arestas que chegam em v tiram a liberdade de [l, r].
            if (v >= 2) {
                for (int j = acha(l[v]); j <= r[v]; j = acha(j)) {
                    livres.soma(j, -1);
                    prox[j] = j + 1;
                }
            }
            // Para r[i] = v, só as arestas que saem de livres são mantidas.
            for (int i : consultas[v])
                total += livres.prefixo(v) - livres.prefixo(l[i] - 1);
        }
        cout << total << '\n';
    }
}
