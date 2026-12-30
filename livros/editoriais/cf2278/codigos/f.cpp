#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;

        // dp[v] = sequências do tamanho atual que começam em m + 2, terminam
        // em v e têm a < 2b em todo par de vizinhos (a, b).
        int topo = m + 2;
        vector<int> dp(topo + 1, 0), pre(topo + 2, 0);
        dp[topo] = 1;  // tamanho 1

        long long resposta = 0;
        for (int tam = 2; tam <= n; tam++) {
            // pre[v] = dp[0] + ... + dp[v - 1]
            for (int v = 0; v <= topo; v++) {
                pre[v + 1] = pre[v] + dp[v];
                if (pre[v + 1] >= MOD) pre[v + 1] -= MOD;
            }
            // O valor b vem depois de algum a em [b, 2b - 1].
            for (int b = 2; b <= topo; b++) {
                int maior = min(2 * b - 1, topo);
                dp[b] = pre[maior + 1] - pre[b];
                if (dp[b] < 0) dp[b] += MOD;
            }
            // Parte que termina em 2 com este tamanho; o resto são uns.
            resposta += dp[2];
        }
        cout << resposta % MOD << '\n';
    }
}
