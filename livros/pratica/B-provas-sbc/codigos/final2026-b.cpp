// Final 2026 B (Between Two Cameras): ordena pelos ângulos da primeira
// câmera e soma os produtos dos pares fora de ordem na segunda. O(N log N).
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll d;
    cin >> n >> d;
    vector<array<ll, 3>> g(n);
    for (auto& [x, y, w] : g) cin >> x >> y >> w;
    // Tangentes y/x e y/(d-x), comparadas em cruz: até 10^18.
    vi e(n), f(n), pos(n);
    iota(all(e), 0), iota(all(f), 0);
    sort(all(e), [&](int i, int j) {
        return g[i][1] * g[j][0] < g[j][1] * g[i][0];
    });
    sort(all(f), [&](int i, int j) {
        return g[i][1] * (d - g[j][0]) < g[j][1] * (d - g[i][0]);
    });
    for (int i = 0; i < n; i++) pos[f[i]] = i;
    Fenwick bit(n);
    ll total = 0, vistos = 0;
    for (int i : e) {
        // Quem veio antes na primeira e vem depois na segunda.
        total += g[i][2] * (vistos - bit.soma(pos[i]));
        bit.add(pos[i], g[i][2]);
        vistos += g[i][2];
    }
    cout << total << "\n";
}
