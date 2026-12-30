#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // Ordem em que todo pai vem antes dos filhos (sem recursão).
        vector<int> pai(n + 1), ordem = {1};
        for (int i = 0; i < (int)ordem.size(); i++) {
            int u = ordem[i];
            for (int v : adj[u])
                if (v != pai[u]) {
                    pai[v] = u;
                    ordem.push_back(v);
                }
        }

        auto par = [&](int v) { return adj[v].size() % 2 == 0; };

        // ruins[v]: vizinhos w de v tais que chegar a w vindo de v deixa em
        // derrota quem vai jogar. Na subida, contamos só os filhos.
        vector<int> ruins(n + 1);
        vector<char> desce(n + 1);  // derrota em v, vindo do pai
        for (int i = n - 1; i > 0; i--) {
            int v = ordem[i];
            desce[v] = par(v) && ruins[v] == 0;
            ruins[pai[v]] += desce[v];
        }
        // Na descida, acrescentamos o pai p visto a partir do filho v:
        // ruins[p] já está completo, e tiramos dele o próprio v.
        for (int i = 1; i < n; i++) {
            int v = ordem[i], p = pai[v];
            bool sobe = par(p) && ruins[p] - desce[v] == 0;
            ruins[v] += sobe;
        }

        vector<int> raizes;
        for (int v = 1; v <= n; v++)
            if (par(v) && ruins[v] == 0) raizes.push_back(v);

        if (raizes.empty()) {
            cout << "Alice\n";
            continue;
        }
        cout << "Bob\n" << raizes.size() << '\n';
        for (int v : raizes) cout << v << ' ';
        cout << '\n';
    }
}
