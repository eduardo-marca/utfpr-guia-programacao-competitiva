// CSES 1144 (Salary Queries): salários mudam; contar quantos estão em
// [a, b]. Offline: comprime todos os valores que aparecem (salários
// iniciais e novos) e usa uma Fenwick indexada pelo valor comprimido.
// O((n + q) log(n + q)).
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vi p(n);
    for (int& x : p) cin >> x;
    vector<array<int, 3>> ops(q);   // {tipo, x, y}; tipo 0 = '!', 1 = '?'
    vi vals(all(p));
    for (auto& [tp, x, y] : ops) {
        char c;
        cin >> c >> x >> y;
        tp = (c == '?');
        if (!tp) vals.push_back(y);
    }
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    auto id = [&](int v) {         // índice comprimido do valor v
        return int(lower_bound(all(vals), v) - vals.begin());
    };
    Fenwick f(sz(vals));
    for (int x : p) f.add(id(x), 1);
    for (auto [tp, x, y] : ops) {
        if (!tp) {                  // ! k x: o funcionário x-1 passa a y
            f.add(id(p[x - 1]), -1);
            p[x - 1] = y;
            f.add(id(y), 1);
        } else {                    // ? a b: valores comprimidos em [l, r)
            int l = id(x);
            int r = upper_bound(all(vals), y) - vals.begin();
            cout << f.soma(r) - f.soma(l) << '\n';
        }
    }
}
