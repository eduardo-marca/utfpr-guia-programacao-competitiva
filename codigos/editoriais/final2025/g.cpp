#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2025 G (Gridoland Power Gauge): fluxo máximo numa grade com
// capacidade C + tR nas células, no melhor t. Corte mínimo = caminho mínimo
// entre faces; busca binária na inclinação do corte. O(NM log(NM) log K).


// Union-Find (DSU): conjuntos disjuntos com união e busca do representante.
// Compressão de caminho + união por tamanho: O(alfa(n)) amortizado por
// operação (praticamente constante). Elementos 0..n-1.
struct DSU {
    vi pai, tam;
    int componentes;
    DSU(int n) : pai(n), tam(n, 1), componentes(n) {
        iota(all(pai), 0);
    }
    int find(int x) {               // representante do conjunto de x
        return pai[x] == x ? x : pai[x] = find(pai[x]);
    }
    bool unir(int a, int b) {       // false se já estavam juntos
        a = find(a), b = find(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) swap(a, b);
        pai[b] = a;                 // a árvore menor fica embaixo
        tam[a] += tam[b];
        componentes--;
        return true;
    }
    bool mesmo(int a, int b) { return find(a) == find(b); }
    int tamanho(int x) { return tam[find(x)]; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p;
    ll kmax;
    cin >> n >> m >> p >> kmax;
    vll c(n * m), r(n * m);
    for (ll& x : c) cin >> x;
    for (ll& x : r) cin >> x;
    // cabo[0]: da célula para a de baixo; cabo[1]: para a da direita
    vector<vi> cabo(2, vi(n * m, 0));
    while (p--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        cabo[x1 == x2][(min(x1, x2) - 1) * m + min(y1, y2) - 1] = 1;
    }
    // quinas (i, j), 0 <= i <= n, 0 <= j <= m; a célula (i, j) toca as
    // quinas (i, j), (i, j+1), (i+1, j) e (i+1, j+1)
    auto quina = [&](int i, int j) { return i * (m + 1) + j; };
    DSU d((n + 1) * (m + 1));
    for (int j = 2; j <= m; j++) d.unir(quina(0, 1), quina(0, j));
    for (int i = 1; i < n; i++) d.unir(quina(0, 1), quina(i, m));
    for (int i = 2; i <= n; i++) d.unir(quina(1, 0), quina(i, 0));
    for (int j = 1; j < m; j++) d.unir(quina(1, 0), quina(n, j));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {   // sem cabo: as duas faces se juntam
            if (i + 1 < n && !cabo[0][i * m + j])
                d.unir(quina(i + 1, j), quina(i + 1, j + 1));
            if (j + 1 < m && !cabo[1][i * m + j])
                d.unir(quina(i, j + 1), quina(i + 1, j + 1));
        }
    int ini = d.find(quina(0, 1)), fim = d.find(quina(1, 0));
    vector<vi> cels(sz(d.pai));         // células que tocam cada face
    vector<array<int, 4>> faces(n * m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            for (int q = 0; q < 4; q++) {
                int f = d.find(quina(i + q / 2, j + q % 2));
                faces[i * m + j][q] = f;
                cels[f].push_back(i * m + j);
            }
    // corte mínimo no instante t: {capacidade, inclinação}
    auto corte = [&](ll t) {
        // só a célula da represa já é um corte: nada acima dela interessa
        pll melhor = {c[0] + t * r[0], r[0]};
        vector<pll> dist(sz(cels), melhor);
        vector<char> usada(n * m, 0);
        priority_queue<pair<pll, int>, vector<pair<pll, int>>, greater<>> pq;
        dist[ini] = {0, 0};
        pq.push({dist[ini], ini});
        while (!pq.empty()) {
            auto [df, f] = pq.top();
            pq.pop();
            if (df != dist[f]) continue;
            if (f == fim) break;
            for (int x : cels[f]) {
                if (usada[x]) continue;
                usada[x] = 1;           // a primeira face é a mais próxima
                pll nd = {df.first + c[x] + t * r[x], df.second + r[x]};
                for (int g : faces[x])
                    if (nd < dist[g]) dist[g] = nd, pq.push({nd, g});
            }
        }
        return dist[fim];
    };
    ll lo = 0, hi = kmax, res = 0;
    while (lo <= hi) {
        ll t = (lo + hi) / 2;
        auto [cap, incl] = corte(t);
        res = max(res, cap);
        if (incl == 0) break;           // nenhum outro t passa deste valor
        if (incl > 0) lo = t + 1;
        else hi = t - 1;
    }
    cout << res << '\n';
}
