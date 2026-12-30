// Final 2026 H (Hazel's Harvest): a árvore i serve para o pedido (K, V) a
// partir do ano max(Y, V + Y - H). O K-ésimo menor desses anos sai de uma
// segment tree persistente e de busca binária. O((N + Q log N) log N).
#include "capitulos/05-estruturas-de-dados/codigos/segtree-persistente.cpp"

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
