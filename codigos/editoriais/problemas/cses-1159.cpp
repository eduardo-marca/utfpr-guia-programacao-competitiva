#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> h(n), s(n), k(n);
    for (int& v : h) cin >> v;
    for (int& v : s) cin >> v;
    for (int& v : k) cin >> v;

    vector<int> dp(x + 1, 0);  // dp[c]: mais páginas gastando até c
    for (int i = 0; i < n; i++) {
        int resta = k[i];
        for (int p = 1; resta > 0; p *= 2) {
            int q = min(p, resta);  // pacote com q cópias
            resta -= q;
            int preco = q * h[i], paginas = q * s[i];
            for (int c = x; c >= preco; c--)
                dp[c] = max(dp[c], dp[c - preco] + paginas);
        }
    }
    cout << dp[x] << '\n';
}
