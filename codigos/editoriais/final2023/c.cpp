#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
#define all(x) (x).begin(), (x).end()

// Final 2023 C (Candy Rush): cada marca ganha um peso aleatório, com soma
// zero. Um trecho serve se a soma dos pesos é zero: prefixos iguais, com
// erro de probabilidade desprezível. O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    typedef unsigned long long ull;      // a soma é módulo 2^64
    vector<ull> peso(k);
    ull soma = 0;
    for (int i = 1; i < k; i++) peso[i] = rng(), soma += peso[i];
    peso[0] = -soma;
    vector<pair<ull, int>> pre(n + 1);
    ull s = 0;
    pre[0] = {0, 0};
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        s += peso[c - 1];
        pre[i] = {s, i};
    }
    sort(all(pre));
    int resp = 0;
    for (int i = 0, ini = 0; i <= n; i++) {
        if (pre[i].first != pre[ini].first) ini = i;
        resp = max(resp, pre[i].second - pre[ini].second);
    }
    cout << resp << "\n";
}
