#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
#define all(x) (x).begin(), (x).end()

// SBC 2023 H (Honroso Trabalhador): maior lucro com união de
// intervalos. Processa por início, com dois heaps. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll s;
    cin >> n >> s;
    vector<array<ll, 3>> t(n);
    for (auto& [l, r, c] : t) cin >> l >> r >> c;
    sort(all(t));
    // dp de um trabalho: maior lucro se ele é o último, até o fim dele
    priority_queue<pll, vector<pll>, greater<pll>> ativos;  // (fim, dp)
    priority_queue<pll> melhor;        // (dp - s * fim, fim)
    ll livre = 0;                      // maior dp entre os já terminados
    for (auto [l, r, c] : t) {
        while (!ativos.empty() && ativos.top().first < l) {
            livre = max(livre, ativos.top().second);
            ativos.pop();
        }
        while (!melhor.empty() && melhor.top().second < l) melhor.pop();
        ll dp = livre + s * (r - l + 1) - c;
        if (!melhor.empty())           // emenda no fim do anterior
            dp = max(dp, melhor.top().first + s * r - c);
        ativos.push({r, dp});
        melhor.push({dp - s * r, r});
    }
    for (; !ativos.empty(); ativos.pop())
        livre = max(livre, ativos.top().second);
    cout << livre << '\n';
}
