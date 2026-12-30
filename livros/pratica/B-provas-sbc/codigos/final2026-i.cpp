// Final 2026 I (Imprecise Location): uma varredura acha a menor região que
// contém cada canto; a resposta é o LCA de dois cantos opostos na árvore de
// regiões, com o plano inteiro como raiz (0). O((N + Q) log N).
#include "capitulos/08-arvores/codigos/lca.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vector<array<ll, 4>> ret(n + 1);
    // Eventos em x: 0 = consulta; 1 = região sai; 2 = região entra.
    vector<array<ll, 3>> ev;
    for (int i = 1; i <= n; i++) {
        for (ll& v : ret[i]) cin >> v;
        ev.push_back({ret[i][0], 2, i});
        ev.push_back({ret[i][2], 1, i});
    }
    cin >> q;
    vector<pll> canto(2 * q);
    for (int i = 0; i < q; i++) {
        ll x, y, r;
        cin >> x >> y >> r;
        canto[2 * i] = {x - r, y - r}, canto[2 * i + 1] = {x + r, y + r};
    }
    for (int i = 0; i < 2 * q; i++) ev.push_back({canto[i].first, 0, i});
    sort(all(ev));
    vi pai(n + 1, 0), dono(2 * q);
    // Lados horizontais das regiões ativas: y -> região logo acima dele.
    map<ll, int> lado;
    auto acha = [&](ll y) {
        auto it = lado.lower_bound(y);
        return it == lado.begin() ? 0 : prev(it)->second;
    };
    vector<vi> adj(n + 1);
    for (auto [x, tipo, i] : ev) {
        if (tipo == 0) {
            dono[i] = acha(canto[i].second);
        } else if (tipo == 1) {
            lado.erase(ret[i][1]), lado.erase(ret[i][3]);
        } else {
            pai[i] = acha(ret[i][1]);
            adj[pai[i]].push_back(i);
            lado[ret[i][1]] = i, lado[ret[i][3]] = pai[i];
        }
    }
    LCA lca(adj);
    for (int i = 0; i < q; i++) {
        int r = lca.lca(dono[2 * i], dono[2 * i + 1]);
        if (r) cout << r << "\n";
        else cout << "*\n";
    }
}
