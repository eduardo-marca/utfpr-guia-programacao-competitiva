#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end());

    long long melhor = LLONG_MAX;  // menor distância ao quadrado até agora
    // Pontos já vistos que ainda estão perto em x, ordenados por y.
    set<pair<long long, long long>> faixa;
    int esq = 0;
    for (auto [x, y] : p) {
        // Tira os que ficaram longe demais à esquerda.
        while (esq < n && p[esq].first < x &&
               (x - p[esq].first) * (x - p[esq].first) >= melhor) {
            faixa.erase({p[esq].second, p[esq].first});
            esq++;
        }
        // Só interessa quem está a até d de distância também em y.
        long long d = (long long)sqrtl((long double)melhor) + 1;
        auto it = faixa.lower_bound({y - d, LLONG_MIN});
        for (; it != faixa.end() && it->first <= y + d; ++it) {
            long long dx = x - it->second, dy = y - it->first;
            melhor = min(melhor, dx * dx + dy * dy);
        }
        faixa.insert({y, x});
    }
    cout << melhor << '\n';
}
