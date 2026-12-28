#include <bits/stdc++.h>
using namespace std;

// DSU sem compressão de caminho, para poder desfazer uniões.
struct DSU {
    vector<int> pai, tam, historico;  // historico: raízes penduradas
    int unioes = 0;
    DSU(int n) : pai(n), tam(n, 1) { iota(pai.begin(), pai.end(), 0); }
    int raiz(int v) const {
        while (pai[v] != v) v = pai[v];
        return v;
    }
    void unir(int a, int b) {
        a = raiz(a), b = raiz(b);
        if (a == b) return;
        if (tam[a] < tam[b]) swap(a, b);
        pai[b] = a;
        tam[a] += tam[b];
        historico.push_back(b);
        unioes++;
    }
    void desfaz_ate(int quantas) {
        while (unioes > quantas) {
            int b = historico.back();
            historico.pop_back();
            tam[pai[b]] -= tam[b];
            pai[b] = b;
            unioes--;
        }
    }
};

struct Resolve {
    int tempos;                               // instantes 0 .. tempos-1
    vector<vector<pair<int, int>>> arestas;   // de cada nó da segment tree
    DSU dsu;

    Resolve(int t, int vertices)
        : tempos(t), arestas(4 * t), dsu(vertices) {}

    // Guarda a aresta e nos nós que cobrem os instantes de ini a fim.
    void poe(int no, int l, int r, int ini, int fim, pair<int, int> e) {
        if (fim < l || r < ini) return;
        if (ini <= l && r <= fim) {
            arestas[no].push_back(e);
            return;
        }
        int m = (l + r) / 2;
        poe(2 * no, l, m, ini, fim, e);
        poe(2 * no + 1, m + 1, r, ini, fim, e);
    }
    void poe(int ini, int fim, pair<int, int> e) {
        if (ini <= fim) poe(1, 0, tempos - 1, ini, fim, e);
    }

    // Une ao descer, responde nas folhas e desfaz ao subir.
    void percorre(int no, int l, int r) {
        int antes = dsu.unioes;
        for (auto [u, v] : arestas[no]) dsu.unir(u, v);
        if (l == r) {
            cout << dsu.unioes << '\n';
        } else {
            int m = (l + r) / 2;
            percorre(2 * no, l, m);
            percorre(2 * no + 1, m + 1, r);
        }
        dsu.desfaz_ate(antes);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, q;
        cin >> n >> m >> q;
        // O intervalo [l, r] é a aresta entre os cortes l-1 e r.
        Resolve s(q + 1, n + 1);
        vector<pair<int, int>> atual(m);
        vector<int> desde(m, 0);  // instante em que a aresta atual surgiu
        for (auto& [l, r] : atual) {
            cin >> l >> r;
            l--;
        }
        for (int i = 1; i <= q; i++) {
            int p, l, r;
            cin >> p >> l >> r;
            p--;
            s.poe(desde[p], i - 1, atual[p]);
            atual[p] = {l - 1, r};
            desde[p] = i;
        }
        for (int p = 0; p < m; p++) s.poe(desde[p], q, atual[p]);
        s.percorre(1, 0, q);
    }
}
