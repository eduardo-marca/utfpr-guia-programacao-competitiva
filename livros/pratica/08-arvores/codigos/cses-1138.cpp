// CSES 1138 (Path Queries): valores nos vértices; muda o valor de s, ou
// pergunta a soma dos valores no caminho da raiz (1) até s. Euler tour:
// mudar s em d soma d ao caminho de todos os vértices da subárvore de s,
// um intervalo [tin, tout). Fenwick sobre as diferenças. O((n+q) log n).
// Cole aqui o Euler tour e a Fenwick da apostila:
#include "capitulos/08-arvores/codigos/euler-tour.cpp"
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vll val(n);
    for (ll& x : val) cin >> x;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    EulerTour E(adj, 0);
    Fenwick F(n + 1);                   // diferenças: soma(tin + 1) = resposta
    auto soma_sub = [&](int v, ll d) {  // soma d ao caminho de toda a subárvore
        F.add(E.tin[v], d), F.add(E.tout[v], -d);
    };
    for (int v = 0; v < n; v++) soma_sub(v, val[v]);
    while (q--) {
        int tipo, s;
        cin >> tipo >> s;
        s--;
        if (tipo == 1) {
            ll x;
            cin >> x;
            soma_sub(s, x - val[s]), val[s] = x;
        } else {
            cout << F.soma(E.tin[s] + 1) << '\n';
        }
    }
}
