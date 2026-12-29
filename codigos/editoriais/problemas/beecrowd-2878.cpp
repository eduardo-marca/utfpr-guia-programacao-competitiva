#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Conta pares i < j com fim[i] > fim[j], depois de ordenar pelo início.
ll cruzamentos(vector<pair<int, int>> cortes) {
    sort(cortes.begin(), cortes.end());
    int n = cortes.size();
    vector<int> fins;
    for (auto [a, b] : cortes) fins.push_back(b);
    sort(fins.begin(), fins.end());

    vector<int> bit(n + 1, 0);  // Fenwick sobre a posição do fim
    ll total = 0;
    for (int i = 0; i < n; i++) {
        int b = cortes[i].second;
        int pos = lower_bound(fins.begin(), fins.end(), b) - fins.begin() + 1;
        int menores = 0;  // cortes anteriores que terminam antes deste
        for (int p = pos; p > 0; p -= p & -p) menores += bit[p];
        total += i - menores;
        for (int p = pos; p <= n; p += p & -p) bit[p]++;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y, h, v;
    cin >> x >> y >> h >> v;
    vector<pair<int, int>> horizontais(h), verticais(v);
    for (auto& [a, b] : horizontais) cin >> a >> b;
    for (auto& [a, b] : verticais) cin >> a >> b;

    ll pedacos = 1 + h + v + (ll)h * v;
    pedacos += cruzamentos(horizontais) + cruzamentos(verticais);
    cout << pedacos << '\n';
}
