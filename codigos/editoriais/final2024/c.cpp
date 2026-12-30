#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2024 C (Cindy's Christmas Challenge): distância de edição de um
// trecho até R letras 'R' seguidas de B letras 'B'. Corte ótimo: pontas,
// quatro quebras ou o mínimo de (B - R nos prefixos). O((N + W) log N).


// Sparse table: consultas de mínimo em intervalo [l, r] de um vetor
// ESTÁTICO. Construção O(n log n); consulta O(1). Índices a partir de 0.
// Serve para qualquer operação idempotente (min, max, mdc, and, or).
struct SparseTable {
    vector<vll> t;          // t[k][i] = min de a[i .. i + 2^k - 1]
    SparseTable(const vll& a) : t(1, a) {
        int n = sz(a);
        for (int k = 1; (1 << k) <= n; k++) {
            t.emplace_back(n - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= n; i++)
                t[k][i] = min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        }
    }
    ll query(int l, int r) {    // min de a[l..r], com l <= r
        int k = __lg(r - l + 1);    // dois blocos de 2^k que cobrem [l, r]
        return min(t[k][l], t[k][r - (1 << k) + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int qr, qb, w;
    string s;
    cin >> qr >> qb >> s >> w;
    int n = sz(s);
    vi pr(n + 1, 0), pb(n + 1, 0);      // letras R e B nos prefixos
    vll h(n + 1, 0);
    for (int k = 1; k <= n; k++) {
        pr[k] = pr[k - 1] + (s[k - 1] == 'R');
        pb[k] = pb[k - 1] + (s[k - 1] == 'B');
        // h[k] = pb - pr, com a posição junto para saber quem é o mínimo
        h[k] = (ll)(pb[k] - pr[k]) * (n + 1) + k;
    }
    SparseTable menor(h);
    while (w--) {
        int l, u;
        cin >> l >> u;
        l--;                            // corte k em l..u: s[l..k), s[k..u)
        auto custo = [&](int k) {
            return max(k - l - qr, 0) + max(qr - (pr[k] - pr[l]), 0)
                 + max(u - k - qb, 0) + max(qb - (pb[u] - pb[k]), 0);
        };
        int p1 = min(l + qr, u), p2 = max(u - qb, l);
        // último corte com no máximo qr letras R à esquerda
        int kr = int(upper_bound(pr.begin() + l, pr.begin() + u + 1,
                                 pr[l] + qr) - pr.begin()) - 1;
        // primeiro corte com no máximo qb letras B à direita
        int kb = int(lower_bound(pb.begin() + l, pb.begin() + u + 1,
                                 pb[u] - qb) - pb.begin());
        int res = custo(l);
        for (int k : {u, p1, p2, kr, kb}) res = min(res, custo(k));
        // faltam R e B, e os dois comprimentos têm a mesma situação
        int a = max(kb, min(p1, p2)), b = min(kr, max(p1, p2));
        if (a <= b) {
            ll m = menor.query(a, b), k = m % (n + 1);
            if (k < 0) k += n + 1;
            res = min(res, custo((int)k));
        }
        cout << res << '\n';
    }
}
