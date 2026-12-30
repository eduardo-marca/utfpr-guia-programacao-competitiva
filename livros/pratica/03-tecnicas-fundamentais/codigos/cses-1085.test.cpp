// Compara com uma DP O(n^2 k) sobre todas as divisões.
#include "scripts/teste_solucao.hpp"
#include "cses-1085.cpp"
#undef main

ll bruta(const vll& x, int k) {
    int n = sz(x);
    const ll INF = LLONG_MAX;
    // dp[j][i]: melhor maior soma dividindo x[0..i-1] em j pedaços
    vector<vll> dp(k + 1, vll(n + 1, INF));
    dp[0][0] = 0;
    for (int j = 1; j <= k; j++)
        for (int i = 1; i <= n; i++) {
            ll s = 0;
            for (int l = i; l >= 1; l--) {  // último pedaço x[l-1..i-1]
                s += x[l - 1];
                if (dp[j - 1][l - 1] < INF)
                    dp[j][i] = min(dp[j][i], max(dp[j - 1][l - 1], s));
            }
        }
    // exatamente k pedaços não vazios (k <= n sempre permite)
    return dp[k][n];
}

int main() {
    // exemplo do texto: [4 1 3 | 6 | 2 5], maior soma 8; com M = 7 o
    // guloso precisa de 4 pedaços ([4 1] [3] [6] [2 5])
    assert(roda("6 3\n4 1 3 6 2 5\n") == "8\n");
    assert(bruta({4, 1, 3, 6, 2, 5}, 3) == 8);
    assert(roda("6 4\n4 1 3 6 2 5\n") == "7\n");  // M = 7 pede 4 pedaços
    mt19937 rng(1085);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1, k = rng() % n + 1;
        vll x(n);
        string in = to_string(n) + " " + to_string(k) + "\n";
        for (ll& v : x) v = rng() % 10 + 1, in += to_string(v) + " ";
        assert(roda(in + "\n") == to_string(bruta(x, k)) + "\n");
    }
    // valores grandes: a soma passa de 2^31
    string in = "200000 1\n";
    for (int i = 0; i < 200000; i++) in += "1000000000 ";
    assert(roda(in + "\n") == "200000000000000\n");
}
