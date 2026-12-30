#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2025 I (Infiltration Route): dois caminhos disjuntos, um nos
// andares 1..N e outro nos N+1..2N (menos N), avançando sempre o que está
// atrás. Cada estado guarda um bitset com os inícios do segundo caminho.
// O(N^2 + N M) operações de bitset.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int MAX = 501;
    int n, m;
    cin >> n >> m;
    vector<vi> baixo(n + 1), alto(n + 1);          // saídas em cada metade
    vector<pii> ponte;                             // da baixa para a alta
    while (m--) {
        int s, t;
        cin >> s >> t;
        if (t <= n) baixo[s].push_back(t);
        else if (s > n) alto[s - n].push_back(t - n);
        else ponte.push_back({s, t - n});
    }
    // r[u][v][b]: caminhos 1 -> u e b -> v, sem número em comum
    vector<vector<bitset<MAX>>> r(n + 1, vector<bitset<MAX>>(n + 1));
    for (int b = 2; b <= n; b++) r[1][b][b] = true;
    for (int lim = 1; lim <= n; lim++)             // min(u, v) = lim
        for (int o = lim + 1; o <= n; o++) {
            for (int u : baixo[lim])
                if (u != o) r[u][o] |= r[lim][o];
            for (int v : alto[lim])
                if (v != o) r[o][v] |= r[o][lim];
        }
    // com o primeiro parado em x, o segundo segue sozinho de w > x até N
    vi prox(n + 1, -1);
    prox[n] = n;
    for (int w = n - 1; w >= 1; w--)
        for (int z : alto[w])
            if (prox[z] != -1) prox[w] = z;
    int u = -1, v = -1, b = -1;
    for (auto [x, y] : ponte)
        for (int w = x + 1; w <= n; w++)
            if (prox[w] != -1 && r[x][w][y]) u = x, v = w, b = y;
    if (u != -1) {
        vi c1, c2;                                 // refaz de trás para frente
        vector<vi> ant_b(n + 1), ant_a(n + 1);
        for (int x = 1; x <= n; x++) {
            for (int y : baixo[x]) ant_b[y].push_back(x);
            for (int y : alto[x]) ant_a[y].push_back(x);
        }
        for (int w = v; w != n; w = prox[w])       // cauda do segundo
            c2.push_back(prox[w]);
        reverse(all(c2));
        c1.push_back(u), c2.push_back(v);
        while (u != 1 || v != b) {
            bool achou = false;
            for (int x : ant_b[u])
                if (!achou && x < v && r[x][v][b])
                    u = x, c1.push_back(u), achou = true;
            if (achou) continue;
            for (int x : ant_a[v])
                if (!achou && x < u && r[u][x][b])
                    v = x, c2.push_back(v), achou = true;
        }
        reverse(all(c1)), reverse(all(c2));
        cout << sz(c1) + sz(c2) << '\n';
        for (int x : c1) cout << x << ' ';
        for (int x : c2) cout << x + n << ' ';
        cout << '\n';
    } else {
        cout << "*\n";
    }
}
