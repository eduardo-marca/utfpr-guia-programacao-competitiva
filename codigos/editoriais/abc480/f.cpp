#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    const long long parte = accumulate(a.begin(), a.end(), 0LL) / m;

    // soma[c]: tamanho total dos bolos do conjunto c.
    // dp[c]: maior número de grupos fechados ao pôr em fila os bolos de c.
    // Um grupo se fecha quando a soma até ali é múltipla de parte.
    vector<long long> soma(1 << n, 0);
    vector<int> dp(1 << n, 0);
    for (int c = 1; c < (1 << n); c++) {
        int b = __builtin_ctz(c);
        soma[c] = soma[c & (c - 1)] + a[b];
        for (int i = 0; i < n; i++)  // i é o último bolo da fila
            if (c >> i & 1) dp[c] = max(dp[c], dp[c ^ (1 << i)]);
        if (soma[c] % parte == 0) dp[c]++;
    }
    cout << m - dp[(1 << n) - 1] << '\n';
}
