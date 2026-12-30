#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2026 H (Hazel's Harvest): a árvore i serve para o pedido (K, V) a
// partir do ano max(Y, V + Y - H). O K-ésimo menor desses anos sai de uma
// segment tree persistente e de busca binária. O((N + Q log N) log N).

// Segment tree persistente de somas: cada add cria uma nova versão sem
// alterar as antigas (copia só os O(log n) nós do caminho).
// Posições em [0, n). A versão vazia (tudo 0) é a raiz 0.
//   int r2 = st.add(r1, i, v);  // nova versão: a de r1 com a[i] += v
//   st.query(r, l, r2)          // soma de a[l..r2] na versão de raiz r
//   st.kth(ra, rb, k)           // menor i com soma(rb) - soma(ra) de
//                               // [0..i] > k (k-ésimo menor, ver texto)
// Cada operação O(log n); memória O(n + q log n) nós.
struct SegPersistente {
    struct No { ll s; int e, d; };
    int n;
    vector<No> t{{0, 0, 0}};      // nó 0: árvore vazia, filhos dela mesma
    SegPersistente(int n) : n(n) {}
    int add(int no, int l, int r, int i, ll v) {
        t.push_back(t[no]);       // copia o nó; o original fica intacto
        int k = sz(t) - 1;
        t[k].s += v;
        if (l < r) {
            int m = (l + r) / 2;
            if (i <= m) { int c = add(t[k].e, l, m, i, v); t[k].e = c; }
            else { int c = add(t[k].d, m + 1, r, i, v); t[k].d = c; }
        }
        return k;
    }
    ll query(int no, int l, int r, int ql, int qr) {
        if (!no || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[no].s;
        int m = (l + r) / 2;
        return query(t[no].e, l, m, ql, qr) +
               query(t[no].d, m + 1, r, ql, qr);
    }
    int kth(int a, int b, int l, int r, ll k) {   // desce pela diferença
        if (l == r) return l;
        int m = (l + r) / 2;
        ll esq = t[t[b].e].s - t[t[a].e].s;
        if (k < esq) return kth(t[a].e, t[b].e, l, m, k);
        return kth(t[a].d, t[b].d, m + 1, r, k - esq);
    }
    int add(int raiz, int i, ll v) { return add(raiz, 0, n - 1, i, v); }
    ll query(int raiz, int l, int r) { return query(raiz, 0, n - 1, l, r); }
    int kth(int ra, int rb, ll k) { return kth(ra, rb, 0, n - 1, k); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vector<pll> arv(n);                   // (Y, D), com D = Y - H
    vll ds;
    for (auto& [y, d] : arv) {
        ll h;
        cin >> y >> h;
        d = y - h;
        ds.push_back(d);
    }
    sort(all(arv));
    sort(all(ds));
    // raiz[j]: as j árvores plantadas primeiro, contadas pelo D.
    SegPersistente st(n);
    st.t.reserve(20 * n);
    vi raiz(n + 1, 0);
    for (int j = 0; j < n; j++) {
        int p = lower_bound(all(ds), arv[j].second) - ds.begin();
        raiz[j + 1] = st.add(raiz[j], p, 1);
    }
    cin >> q;
    while (q--) {
        ll k, v;
        cin >> k >> v;
        // Menor j tal que, no ano em que a árvore j é plantada, já há k
        // árvores boas entre as j primeiras (n + 1 se não houver).
        int lo = k, hi = n + 1;
        while (lo < hi) {
            int j = (lo + hi) / 2;
            ll lim = arv[j - 1].first - v;
            int p = upper_bound(all(ds), lim) - ds.begin();
            if (st.query(raiz[j], 0, p - 1) >= k) hi = j;
            else lo = j + 1;
        }
        ll ano = LLONG_MAX;
        if (lo <= n) ano = arv[lo - 1].first;
        // Ou antes disso, quando a k-ésima das j - 1 primeiras cresce.
        if (lo - 1 >= k) ano = min(ano, ds[st.kth(0, raiz[lo - 1], k - 1)] + v);
        cout << ano << "\n";
    }
}
