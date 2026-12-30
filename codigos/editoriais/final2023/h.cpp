#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
#define all(x) (x).begin(), (x).end()

// Final 2023 H (Health in Hazard): cada reta tira um arco da circunferência
// de raio D. Busca binária na primeira previsão em que os arcos cobrem tudo,
// com os arcos ordenados uma só vez. O(N log N).
struct Arco {
    ld ini, fim;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ld VOLTA = 2 * acosl(-1.0L);
    int n;
    ld raio;
    cin >> n >> raio;
    vector<Arco> arcos;
    for (int i = 1; i <= n; i++) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        // (nx, ny): perpendicular à reta, apontando da origem para ela.
        ll c = x1 * y2 - y1 * x2, nx = y2 - y1, ny = x1 - x2;
        if (c < 0) c = -c, nx = -nx, ny = -ny;
        ld dist = c / sqrtl((ld)(nx * nx + ny * ny));
        if (dist >= raio) continue;
        ld meio = atan2l(ny, nx), a = acosl(dist / raio);
        ld ini = meio - a, fim = meio + a;
        if (ini < 0) ini += VOLTA, fim += VOLTA;
        if (fim > VOLTA) {                 // passa pelo zero: divide em dois
            arcos.push_back({0, fim - VOLTA, i});
            fim = VOLTA;
        }
        arcos.push_back({ini, fim, i});
    }
    sort(all(arcos), [](const Arco& a, const Arco& b) {
        return a.ini < b.ini;
    });
    auto cobre = [&](int k) {              // só com as k primeiras retas
        ld ate = 0;
        for (auto& [ini, fim, id] : arcos) {
            if (id > k) continue;
            if (ini > ate) return false;
            ate = max(ate, fim);
        }
        return ate >= VOLTA;
    };
    int lo = 1, hi = n + 1;
    while (lo < hi) {
        int k = (lo + hi) / 2;
        if (cobre(k)) hi = k;
        else lo = k + 1;
    }
    if (lo > n) cout << "*\n";
    else cout << lo << "\n";
}
