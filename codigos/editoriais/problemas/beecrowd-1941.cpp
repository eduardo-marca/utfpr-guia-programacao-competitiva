#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    int m;
    cin >> s >> m;
    int n = s.size();

    // Uma posição especial vale mais do que 2000 letras comuns.
    const int BONUS = 10000;
    vector<int> peso(n, 1);
    while (m--) {
        int p;
        cin >> p;
        peso[p - 1] = BONUS + 1;
    }

    // dp[l][r]: maior peso de um palíndromo dentro de s[l..r]
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = peso[l];
        for (int r = l + 1; r < n; r++) {
            dp[l][r] = max(dp[l + 1][r], dp[l][r - 1]);
            if (s[l] == s[r]) {
                int meio = l + 1 <= r - 1 ? dp[l + 1][r - 1] : 0;
                dp[l][r] = max(dp[l][r], meio + peso[l] + peso[r]);
            }
        }
    }
    cout << dp[0][n - 1] % BONUS << '\n';
}
