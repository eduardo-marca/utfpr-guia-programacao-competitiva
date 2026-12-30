// CSES 2076 (Necessary Roads): as estradas cuja remoção desconecta o
// grafo são as pontes. O(n + m).
// Cole aqui as pontes da apostila (pontes.cpp):
#include "capitulos/07-grafos/codigos/pontes.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    Pontes p(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        p.add(a - 1, b - 1);
    }
    p.resolve();
    vector<pii> res;
    for (int i = 0; i < m; i++)
        if (p.ponte[i]) res.push_back(p.arestas[i]);
    cout << sz(res) << '\n';
    for (auto [a, b] : res) cout << a + 1 << ' ' << b + 1 << '\n';
}
