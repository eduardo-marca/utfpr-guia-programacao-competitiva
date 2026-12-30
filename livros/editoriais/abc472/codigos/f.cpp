#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;

// Somas da fórmula do centroide ao longo de um caminho de arestas.
struct Somas {
    i128 area = 0, mx = 0, my = 0;  // area: dobro da área com sinal

    Somas operator+(const Somas& o) const {
        return {area + o.area, mx + o.mx, my + o.my};
    }
    Somas operator-(const Somas& o) const {
        return {area - o.area, mx - o.mx, my - o.my};
    }
};

struct Ponto {
    long long x, y;
};

// Parcela da aresta orientada de p para q.
Somas aresta(Ponto p, Ponto q) {
    i128 cruz = (i128)p.x * q.y - (i128)p.y * q.x;
    return {cruz, (p.x + q.x) * cruz, (p.y + q.y) * cruz};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<Ponto> p(n);
    for (auto& [x, y] : p) cin >> x >> y;

    // pre[i]: soma das i primeiras arestas, dando duas voltas no polígono.
    vector<Somas> pre(2 * n + 1);
    for (int i = 0; i < 2 * n; i++)
        pre[i + 1] = pre[i] + aresta(p[i % n], p[(i + 1) % n]);

    cout << fixed << setprecision(12);
    while (q--) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        int fim = v > u ? v : v + n;  // o caminho pode passar pelo vértice 1
        // Borda de P': de u até v no sentido anti-horário, e a corda v -> u.
        Somas s = pre[fim] - pre[u] + aresta(p[v], p[u]);
        long double den = 3 * s.area;
        cout << (long double)s.mx / den << ' ' << (long double)s.my / den
             << '\n';
    }
}
