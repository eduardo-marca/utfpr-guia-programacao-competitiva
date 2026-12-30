// CSES 1666 (Building Roads): menor número de estradas novas para ligar
// todas as cidades, e quais são. O(n + m) na prática. Cidades 1..n.
// Cole aqui o DSU da apostila (dsu.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/dsu.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    DSU d(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        d.unir(a - 1, b - 1);
    }
    vector<pii> novas;              // liga cada componente à da cidade 1
    for (int i = 1; i < n; i++)
        if (d.unir(0, i)) novas.push_back({1, i + 1});
    cout << sz(novas) << '\n';
    for (auto [a, b] : novas) cout << a << ' ' << b << '\n';
}
