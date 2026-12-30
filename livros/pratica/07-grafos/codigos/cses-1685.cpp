// CSES 1685 (New Flight Routes): menor número de voos novos para que se
// possa ir de qualquer cidade a qualquer outra. O(n + m).
// Cole aqui as SCCs e a construção da apostila (scc.cpp,
// conexidade-forte.cpp):
#include "capitulos/07-grafos/codigos/conexidade-forte.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    vector<pii> novas = torna_fortemente_conexo(adj);
    cout << sz(novas) << '\n';
    for (auto [a, b] : novas) cout << a + 1 << ' ' << b + 1 << '\n';
}
