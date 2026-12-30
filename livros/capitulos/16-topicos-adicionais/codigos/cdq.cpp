#include "../../05-estruturas-de-dados/codigos/fenwick.cpp"
// Divisão e conquista CDQ: dominância em 3D. Para cada ponto i, conta os
// j != i com a[j] <= a[i], b[j] <= b[i] e c[j] <= c[i].
// Ordena por (a, b, c) e divide ao meio: a contribuição da metade
// esquerda para a direita é um problema 2D (b, c), resolvido ordenando
// por b e com uma Fenwick em c. O(n log^2 n). c deve estar em [0, C).
vi dominancia3d(const vector<array<int, 3>>& p, int C) {
    int n = sz(p);
    vi id(n), rep(n), mult(n, 0), cnt(n, 0), u;
    iota(all(id), 0);
    sort(all(id), [&](int x, int y) { return p[x] < p[y]; });
    for (int i : id) {                    // pontos iguais: um representante
        if (u.empty() || p[u.back()] != p[i]) u.push_back(i);
        rep[i] = u.back(), mult[u.back()]++;
    }
    Fenwick fw(C);
    auto rec = [&](auto&& self, int l, int r) -> void {   // u[l..r)
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        self(self, l, m), self(self, m, r);
        vi esq(u.begin() + l, u.begin() + m), dir(u.begin() + m, u.begin() + r);
        auto porb = [&](int x, int y) { return p[x][1] < p[y][1]; };
        sort(all(esq), porb), sort(all(dir), porb);
        int k = 0;
        for (int j : dir) {               // esquerda tem a menor: basta b, c
            for (; k < sz(esq) && p[esq[k]][1] <= p[j][1]; k++)
                fw.add(p[esq[k]][2], mult[esq[k]]);
            cnt[j] += fw.soma(p[j][2] + 1);
        }
        for (int i = 0; i < k; i++) fw.add(p[esq[i]][2], -mult[esq[i]]);
    };
    rec(rec, 0, sz(u));
    vi res(n);
    for (int i = 0; i < n; i++) res[i] = cnt[rep[i]] + mult[rep[i]] - 1;
    return res;
}
