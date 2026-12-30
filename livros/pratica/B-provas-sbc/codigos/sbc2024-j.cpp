// SBC 2024 J (Jornada Colorida): circuito euleriano sem duas estradas
// seguidas da mesma cor. Forma pares de cores diferentes em cada cidade
// e junta os circuitos trocando pares. O(m log m).
// Cole aqui o DSU da apostila (dsu.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/dsu.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 2>> e(m);
    vi cor(m);
    vector<vi> inc(n);                 // estradas de cada cidade
    for (int i = 0; i < m; i++) {
        cin >> e[i][0] >> e[i][1] >> cor[i];
        for (int& v : e[i]) inc[--v].push_back(i);
    }
    vector<array<int, 2>> par(m);      // par[i][l]: vizinha de i na ponta l
    DSU d(m);
    bool ok = true;
    for (int v = 0; v < n && ok; v++) {
        auto& a = inc[v];
        int g = sz(a), h = g / 2;
        sort(all(a), [&](int x, int y) { return cor[x] < cor[y]; });
        ok = g % 2 == 0;
        for (int i = 0; i < h && ok; i++) {
            ok = cor[a[i]] != cor[a[i + h]];
            d.unir(a[i], a[i + h]);
        }
    }
    for (int v = 0; v < n && ok; v++) {
        auto& a = inc[v];
        int h = sz(a) / 2;
        for (int i = 1; i < h; i++) {
            // une o par i ao par 0, se forem de circuitos diferentes
            int &x = a[0], &y = a[h], &z = a[i], &w = a[i + h];
            if (!d.unir(x, z)) continue;
            if (cor[x] != cor[z] && cor[y] != cor[w]) swap(y, z);
            else swap(y, w);           // uma das duas trocas sempre serve
        }
        for (int i = 0; i < h; i++) {
            int x = a[i], y = a[i + h];
            par[x][e[x][1] == v] = y;
            par[y][e[y][1] == v] = x;
        }
    }
    vi passeio;
    if (ok) {
        int i = 0, v = e[0][1];        // sai de e[0][0] pela estrada 0
        do {
            passeio.push_back(i);
            i = par[i][e[i][1] == v];
            v = e[i][0] ^ e[i][1] ^ v;
        } while (i != 0);
    }
    if (sz(passeio) < m) {
        cout << "-1\n";
    } else {
        cout << e[0][0] + 1 << '\n';
        for (int i = 0; i < m; i++)
            cout << passeio[i] + 1 << " \n"[i == m - 1];
    }
}
