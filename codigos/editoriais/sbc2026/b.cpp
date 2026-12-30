#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2026 B (Sequências): escolhas x1 < ... < xN com xi em [Li, Ri].
// DP sobre os trechos de valores entre extremos consecutivos. O(N^3).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1e9 + 7;
    int n;
    cin >> n;
    vi l(n), r(n), corte;
    for (int i = 0; i < n; i++) {
        cin >> l[i] >> r[i];
        r[i]++;                          // intervalo [l, r)
        corte.push_back(l[i]), corte.push_back(r[i]);
    }
    sort(all(corte));
    corte.erase(unique(all(corte)), corte.end());
    vll inv(n + 1, 1);
    for (int k = 2; k <= n; k++) inv[k] = (MOD - MOD / k) * inv[MOD % k] % MOD;
    vll dp(n + 1, 0), bin(n + 1);        // dp[i]: x1..xi já escolhidos
    dp[0] = 1;
    for (int t = 0; t + 1 < sz(corte); t++) {
        ll a = corte[t], tam = corte[t + 1] - a;
        bin[0] = 1;                      // bin[k] = C(tam, k)
        for (int k = 1; k <= n; k++)
            bin[k] = k > tam ? 0
                : bin[k - 1] * (tam - k + 1) % MOD * inv[k] % MOD;
        for (int i = n; i >= 1; i--)     // os k últimos caem neste trecho
            for (int k = 1; k <= i; k++) {
                if (l[i - k] > a || r[i - k] <= a) break;
                dp[i] = (dp[i] + dp[i - k] * bin[k]) % MOD;
            }
    }
    cout << dp[n] << '\n';
}
