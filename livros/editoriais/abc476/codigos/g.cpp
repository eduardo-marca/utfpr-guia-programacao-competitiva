#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int BITS = 60;  // 10^18 < 2^60
    // binom[k][c]: quantos números de k bits têm popcount c.
    vector<vector<long long>> binom(BITS + 1, vector<long long>(BITS + 1, 0));
    for (int k = 0; k <= BITS; k++) {
        binom[k][0] = 1;
        for (int c = 1; c <= k; c++)
            binom[k][c] = binom[k - 1][c - 1] + binom[k - 1][c];
    }

    int t;
    cin >> t;
    while (t--) {
        long long l, r;
        cin >> l >> r;
        r++;  // intervalo [l, r)

        // dp[p]: maior subsequência em que o último bloco usou popcount p.
        vector<long long> dp(BITS + 1, 0);
        while (l < r) {
            // Maior bloco [l, l + 2^k) alinhado que cabe no intervalo.
            int k = __builtin_ctzll(l);
            while ((1LL << k) > r - l) k--;
            int base = __builtin_popcountll(l);

            // O popcount escolhido não pode subir de um bloco para o outro.
            long long melhor = 0;  // maior dp[q] com q >= p
            for (int p = BITS; p >= 0; p--) {
                melhor = max(melhor, dp[p]);
                int c = p - base;  // uns nos k bits livres
                dp[p] = melhor + (0 <= c && c <= k ? binom[k][c] : 0);
            }
            l += 1LL << k;
        }
        cout << *max_element(dp.begin(), dp.end()) << '\n';
    }
}
