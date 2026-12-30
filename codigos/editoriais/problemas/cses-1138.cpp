#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<long long> bit;  // árvore de Fenwick, posições de 1 a n

void soma(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

long long prefixo(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    vector<long long> valor(n + 1);
    for (int v = 1; v <= n; v++) cin >> valor[v];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Ordem de uma BFS a partir da raiz: cada pai vem antes dos filhos.
    vector<int> pai(n + 1, 0), ordem = {1};
    for (int i = 0; i < n; i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) {
                pai[v] = ordem[i];
                ordem.push_back(v);
            }
    vector<int> tam(n + 1, 1);  // tamanho de cada subárvore
    for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];

    // A subárvore de v ocupa as posições ent[v] a ent[v] + tam[v] - 1.
    vector<int> ent(n + 1), livre(n + 1);
    ent[1] = 1;
    livre[1] = 2;  // próxima posição livre dentro da subárvore
    for (int i = 1; i < n; i++) {
        int v = ordem[i], p = pai[v];
        ent[v] = livre[p];
        livre[p] += tam[v];
        livre[v] = ent[v] + 1;
    }

    bit.assign(n + 1, 0);
    // O valor de v entra na resposta de toda a subárvore de v.
    auto somaNaSubarvore = [&](int v, long long x) {
        soma(ent[v], x);
        soma(ent[v] + tam[v], -x);
    };
    for (int v = 1; v <= n; v++) somaNaSubarvore(v, valor[v]);

    while (q--) {
        int tipo, s;
        cin >> tipo >> s;
        if (tipo == 1) {
            long long x;
            cin >> x;
            somaNaSubarvore(s, x - valor[s]);
            valor[s] = x;
        } else {
            cout << prefixo(ent[s]) << '\n';
        }
    }
}
