#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2024 B (Bacon Number): caminho ator-filme-ator. BFS só entre os
// filmes, guardando um ator em comum para cada par.
// O(100 * entrada + q * 100^2).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> filmes(m + 1), comum(n, vi(n, 0));
    for (int f = 0; f < n; f++) {
        int k;
        cin >> k;
        while (k--) {
            int a;
            cin >> a;
            for (int g : filmes[a]) comum[f][g] = comum[g][f] = a;
            filmes[a].push_back(f);
        }
    }
    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        vi pai(n, -2), fila = filmes[y];    // de y até x: sai na ordem
        for (int f : fila) pai[f] = -1;
        for (int i = 0; i < sz(fila); i++)
            for (int g = 0; g < n; g++)
                if (comum[fila[i]][g] && pai[g] == -2)
                    pai[g] = fila[i], fila.push_back(g);
        vector<bool> de_x(n, false);
        for (int f : filmes[x]) de_x[f] = true;
        int f = -1;
        for (int g : fila)                  // o filme de x mais perto de y
            if (de_x[g]) { f = g; break; }
        if (f == -1) {
            cout << "-1\n";
            continue;
        }
        vi seq = {x};
        for (; pai[f] != -1; f = pai[f]) {
            seq.push_back(f + 1);
            seq.push_back(comum[f][pai[f]]);
        }
        seq.push_back(f + 1), seq.push_back(y);
        cout << sz(seq) / 2 + 1 << '\n';
        for (int i = 0; i < sz(seq); i++)
            cout << seq[i] << " \n"[i == sz(seq) - 1];
    }
}
