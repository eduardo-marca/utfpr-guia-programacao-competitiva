#include <bits/stdc++.h>
using namespace std;

using Celula = pair<int, int>;  // (linha, coluna), em ordem lexicográfica

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Celula> s(n), t(m);
    for (auto& [r, c] : s) cin >> r >> c;
    for (auto& [r, c] : t) cin >> r >> c;
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    // Deslocamento que leva a célula p à célula q.
    auto desloca = [](Celula p, Celula q) {
        return Celula(q.first - p.first, q.second - p.second);
    };
    // Carimbo s deslocado de k. Continua ordenado.
    auto carimba = [&](Celula k) {
        vector<Celula> v = s;
        for (auto& [r, c] : v) r += k.first, c += k.second;
        return v;
    };

    // Um carimbo cobre a menor célula de t; o outro (ou o mesmo), a maior.
    Celula k1 = desloca(s.front(), t.front());
    Celula k2 = desloca(s.back(), t.back());

    // União sem repetição de dois vetores ordenados.
    vector<Celula> v1 = carimba(k1), v2 = carimba(k2), uniao;
    set_union(v1.begin(), v1.end(), v2.begin(), v2.end(),
              back_inserter(uniao));

    if (uniao == t) {
        cout << 2 << '\n';
        cout << k1.first << ' ' << k1.second << '\n';
        cout << k2.first << ' ' << k2.second << '\n';
    } else {
        cout << -1 << '\n';
    }
}
