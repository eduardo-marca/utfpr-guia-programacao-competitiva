#include <bits/stdc++.h>
using namespace std;

struct Show { int ini, fim, musicas, palco; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Show> shows;
    for (int palco = 0; palco < n; palco++) {
        int m;
        cin >> m;
        while (m--) {
            int i, f, o;
            cin >> i >> f >> o;
            shows.push_back({i, f, o, palco});
        }
    }
    sort(shows.begin(), shows.end(),
         [](const Show& a, const Show& b) { return a.fim < b.fim; });
    vector<int> fins;
    for (auto& s : shows) fins.push_back(s.fim);

    const int IMPOSSIVEL = -1e9;
    int q = shows.size(), total = 1 << n;
    // dp[i][mask]: máximo usando os i primeiros shows, com os palcos
    // visitados formando exatamente mask
    vector<vector<int>> dp(q + 1, vector<int>(total, IMPOSSIVEL));
    dp[0][0] = 0;
    for (int i = 1; i <= q; i++) {
        auto [ini, fim, musicas, palco] = shows[i - 1];
        // quantos shows terminam até o início deste
        int p = upper_bound(fins.begin(), fins.end(), ini) - fins.begin();
        dp[i] = dp[i - 1];  // não assistir
        for (int mask = 0; mask < total; mask++) {
            if (!(mask >> palco & 1)) continue;
            int antes = max(dp[p][mask], dp[p][mask ^ (1 << palco)]);
            dp[i][mask] = max(dp[i][mask], antes + musicas);
        }
    }
    int resp = dp[q][total - 1];
    cout << (resp < 0 ? -1 : resp) << '\n';
}
