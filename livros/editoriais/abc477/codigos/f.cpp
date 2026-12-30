#include <bits/stdc++.h>
using namespace std;

// Fenwick com soma em intervalo e consulta de soma em intervalo
// (posições de 1 a n).
struct Fenwick {
    int n;
    vector<long long> b, c;

    Fenwick(int n) : n(n), b(n + 2, 0), c(n + 2, 0) {}

    void ponto(int i, long long v) {
        for (int p = i; p <= n; p += p & -p) {
            b[p] += v;
            c[p] += v * (i - 1);
        }
    }
    void soma(int l, int r, long long v) {  // v em cada posição de [l, r]
        ponto(l, v);
        ponto(r + 1, -v);
    }
    long long prefixo(int i) const {  // soma das posições 1..i
        long long sb = 0, sc = 0;
        for (int p = i; p > 0; p -= p & -p) {
            sb += b[p];
            sc += c[p];
        }
        return sb * i - sc;
    }
    long long consulta(int l, int r) const {
        return prefixo(r) - prefixo(l - 1);
    }
};

struct Pedido {
    int consulta, c, d, sinal;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> l(n + 1), r(n + 1);
    for (int i = 1; i <= n; i++) cin >> l[i] >> r[i];

    // Linhas A..B = (linhas 1..B) - (linhas 1..A-1). Cada parte é
    // respondida quando a varredura termina a linha correspondente.
    vector<vector<Pedido>> pedidos(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        pedidos[b].push_back({i, c, d, +1});
        pedidos[a - 1].push_back({i, c, d, -1});
    }

    // Posição j da Fenwick: casas pretas na coluna j, nas linhas já vistas.
    Fenwick colunas(m);
    vector<long long> resposta(q, 0);
    for (int i = 1; i <= n; i++) {
        colunas.soma(l[i], r[i], 1);
        for (const auto& p : pedidos[i])
            resposta[p.consulta] += p.sinal * colunas.consulta(p.c, p.d);
    }
    for (long long x : resposta) cout << x << '\n';
}
