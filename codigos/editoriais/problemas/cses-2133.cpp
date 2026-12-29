#include <bits/stdc++.h>
using namespace std;

struct DSU {  // sem compressão, para poder desfazer
    vector<int> pai, tam, historico;
    int comps;
    DSU(int n) : pai(n + 1), tam(n + 1, 1), comps(n) {
        iota(pai.begin(), pai.end(), 0);
    }
    int acha(int x) {
        while (pai[x] != x) x = pai[x];
        return x;
    }
    void une(int a, int b) {
        a = acha(a), b = acha(b);
        if (a == b) return;
        if (tam[a] > tam[b]) swap(a, b);
        pai[a] = b;  // a menor entra na maior
        tam[b] += tam[a];
        historico.push_back(a);
        comps--;
    }
    void desfaz(size_t ate) {
        while (historico.size() > ate) {
            int a = historico.back();
            historico.pop_back();
            tam[pai[a]] -= tam[a];
            pai[a] = a;
            comps++;
        }
    }
};

int k;
vector<vector<pair<int, int>>> no;  // arestas presentes no trecho todo

// A aresta existe nos instantes de a até b
void guarda(int a, int b, pair<int, int> e, int i, int l, int r) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        no[i].push_back(e);
        return;
    }
    int m = (l + r) / 2;
    guarda(a, b, e, 2 * i, l, m);
    guarda(a, b, e, 2 * i + 1, m + 1, r);
}

void percorre(DSU& dsu, int i, int l, int r) {
    size_t antes = dsu.historico.size();
    for (auto [a, b] : no[i]) dsu.une(a, b);
    if (l == r) {
        cout << dsu.comps << ' ';
    } else {
        int m = (l + r) / 2;
        percorre(dsu, 2 * i, l, m);
        percorre(dsu, 2 * i + 1, m + 1, r);
    }
    dsu.desfaz(antes);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m >> k;
    no.resize(4 * (k + 1));
    map<pair<int, int>, int> desde;  // quando cada aresta surgiu
    while (m--) {
        int a, b;
        cin >> a >> b;
        desde[minmax(a, b)] = 0;
    }
    for (int i = 1; i <= k; i++) {
        int t, a, b;
        cin >> t >> a >> b;
        pair<int, int> e = minmax(a, b);
        if (t == 1) {
            desde[e] = i;
        } else {
            guarda(desde[e], i - 1, e, 1, 0, k);
            desde.erase(e);
        }
    }
    for (auto [e, inicio] : desde) guarda(inicio, k, e, 1, 0, k);

    DSU dsu(n);
    percorre(dsu, 1, 0, k);
    cout << '\n';
}
