#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> adj(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            u--, v--;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        string x, y;
        cin >> x >> y;

        // Ordem da BFS: percorrida ao contrário, os filhos vêm antes do pai.
        vector<int> pai(n, -1), ordem = {0};
        for (int i = 0; i < (int)ordem.size(); i++) {
            int u = ordem[i];
            for (int v : adj[u])
                if (v != pai[u]) pai[v] = u, ordem.push_back(v);
        }

        // resto[u]: bits de r, em que u precisa receber P pulsos com
        // P = r (mod 2^h) e h = resto[u].size() é a altura da subárvore.
        // O bit menos significativo fica no FIM do vetor.
        vector<vector<int>> resto(n);
        bool possivel = true;
        for (int i = n - 1; i >= 0 && possivel; i--) {
            int u = ordem[i];
            vector<int>& r = resto[u];  // já reúne as exigências dos filhos

            // P = 2C + y - x, em que C é o que cada filho recebe.
            if (x[u] == '1' && y[u] == '0') {
                // 2C - 1 = 2(C - 1) + 1: subtrai 1 e acrescenta o bit 1.
                int j = (int)r.size() - 1;
                while (j >= 0 && r[j] == 0) r[j--] = 1;
                if (j >= 0) r[j] = 0;
            }
            r.push_back(x[u] != y[u]);

            if (u == 0) break;
            // Junta com o que os irmãos já exigem: os bits baixos em comum
            // devem coincidir, e fica o vetor mais longo.
            vector<int>& p = resto[pai[u]];
            if (p.size() < r.size()) swap(p, r);
            possivel = equal(r.rbegin(), r.rend(), p.rbegin());
            vector<int>().swap(r);  // libera a memória
        }

        if (!possivel) {
            cout << -1 << '\n';
            continue;
        }
        long long resposta = 0;
        for (int bit : resto[0]) resposta = (2 * resposta + bit) % MOD;
        cout << resposta << '\n';
    }
}
