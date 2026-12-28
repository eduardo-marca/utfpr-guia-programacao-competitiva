#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<pair<int, long long>> item(n);  // (preço, valor)
    long long gratis = 0;  // valor dos itens com preço 0 no momento
    for (auto& [c, v] : item) {
        cin >> c >> v;
        gratis += v;
    }
    sort(item.rbegin(), item.rend());  // do mais caro para o mais barato

    // dp[k][s]: maior valor com k itens pagos cuja soma dos excessos
    // (preço menos o preço do item pago mais barato) é no máximo s.
    const long long IMPOSSIVEL = -1;
    vector<vector<long long>> dp(n + 1, vector<long long>(m + 1, IMPOSSIVEL));
    fill(dp[0].begin(), dp[0].end(), 0);

    vector<long long> resposta(m + 1);
    for (int j = item[0].first; j <= m; j++) resposta[j] = gratis;

    for (int i = 0; i < n; i++) {
        auto [c, v] = item[i];
        gratis -= v;  // para j < c, este item é pago

        // O preço de referência cai de item[i-1] para c: o excesso de cada
        // item já visto cresce em queda, e o de k itens, em k * queda.
        int queda = i == 0 ? 0 : item[i - 1].first - c;
        for (int k = 1; k <= i; k++) {
            long long desloc = (long long)k * queda;
            for (int s = m; s >= 0; s--)
                dp[k][s] = s >= desloc ? dp[k][s - desloc] : IMPOSSIVEL;
        }

        // Mochila 0/1: o item novo tem excesso 0.
        for (int k = i; k >= 0; k--)
            for (int s = 0; s <= m; s++)
                if (dp[k][s] != IMPOSSIVEL)
                    dp[k + 1][s] = max(dp[k + 1][s], dp[k][s] + v);

        // Com estes j, os itens pagos são exatamente os i + 1 primeiros.
        int prox = i + 1 < n ? item[i + 1].first : 0;
        for (int j = prox; j < c; j++) {
            int d = c - j;  // preço atual do item pago mais barato
            long long melhor = 0;
            for (int k = 0; k <= i + 1 && k * d <= m; k++)
                melhor = max(melhor, dp[k][m - k * d]);
            resposta[j] = gratis + melhor;
        }
    }
    for (long long r : resposta) cout << r << '\n';
}
