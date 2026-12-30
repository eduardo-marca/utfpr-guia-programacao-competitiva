#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// Final 2023 G (GPS on a Flat Earth): com u = x + y e v = x - y, cada torre
// vira o contorno de um quadrado. Em cada lado do primeiro quadrado, as
// outras torres deixam um intervalo ou no máximo dois pontos. O(N + D log D).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<array<int, 3>> t(n);
    for (auto& [u, v, d] : t) {
        int x, y;
        cin >> x >> y >> d;
        u = x + y, v = x - y;
    }
    auto serve = [&](int u, int v) {
        for (auto [a, b, d] : t)
            if (max(abs(u - a), abs(v - b)) != d) return false;
        return true;
    };
    vector<pii> resp;
    auto poe = [&](int u, int v) {        // u e v têm a mesma paridade
        if ((u - v) % 2 == 0) resp.push_back({(u + v) / 2, (u - v) / 2});
    };
    for (int troca = 0; troca < 2; troca++) {
        // Lados com u fixo; na segunda volta, u e v trocam de papel.
        auto [a0, b0, d0] = t[0];
        for (int u : {a0 - d0, a0 + d0}) {
            int lo = b0 - d0, hi = b0 + d0;
            vi cand;
            bool poucos = false;
            for (auto [a, b, d] : t) {
                int e = abs(u - a);
                if (e > d) lo = 1, hi = 0;
                else if (e == d) lo = max(lo, b - d), hi = min(hi, b + d);
                else poucos = true, cand = {b - d, b + d};
            }
            if (!poucos)
                for (int v = lo; v <= hi; v++) cand.push_back(v);
            for (int v : cand)
                if (!poucos || serve(u, v)) troca ? poe(v, u) : poe(u, v);
        }
        for (auto& [u, v, d] : t) swap(u, v);
    }
    sort(all(resp));
    resp.erase(unique(all(resp)), resp.end());
    for (auto [x, y] : resp) cout << x << " " << y << "\n";
}
