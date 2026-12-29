#include <bits/stdc++.h>
using namespace std;

const int N = 5001;
long long dp[N][N];  // dp[l][r]: custo de separar o trecho l..r
short opt[N][N];     // melhor corte: l..opt | opt+1..r

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> pre[i];
        pre[i] += pre[i - 1];
    }
    for (int i = 1; i <= n; i++) opt[i][i] = i;
    for (int l = n - 1; l >= 1; l--)
        for (int r = l + 1; r <= n; r++) {
            dp[l][r] = LLONG_MAX;
            int de = opt[l][r - 1], ate = min<int>(opt[l + 1][r], r - 1);
            for (int c = de; c <= ate; c++) {
                long long custo = dp[l][c] + dp[c + 1][r];
                if (custo < dp[l][r]) {
                    dp[l][r] = custo;
                    opt[l][r] = c;
                }
            }
            dp[l][r] += pre[r] - pre[l - 1];
        }
    cout << dp[1][n] << '\n';
}
