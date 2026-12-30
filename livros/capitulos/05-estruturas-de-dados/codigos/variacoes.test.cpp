#include "segtree-dinamica.cpp"
#include "segtree-persistente.cpp"
#include "merge-sort-tree.cpp"
#include "segtree-beats.cpp"
int main() {
    mt19937 rng(4);
    // dinâmica: coordenadas grandes, comparando com map
    for (int t = 0; t < 100; t++) {
        ll lo = -(ll)1e9, hi = (ll)1e9;
        SegDin s(lo, hi);
        map<ll, ll> a;
        vll pos;
        for (int k = 0; k < 40; k++) pos.push_back((ll)(rng() % 2000000001) - (ll)1e9);
        for (int k = 0; k < 300; k++) {
            ll i = pos[rng() % sz(pos)];
            if (rng() % 2) { ll v = (ll)(rng() % 21) - 10; s.add(i, v); a[i] += v; }
            else {
                ll j = pos[rng() % sz(pos)];
                if (i > j) swap(i, j);
                ll e = 0;
                for (auto [p, v] : a) if (i <= p && p <= j) e += v;
                assert(s.query(i, j) == e);
            }
        }
    }
    // persistente: todas as versões guardadas
    for (int t = 0; t < 100; t++) {
        int n = 1 + rng() % 20;
        SegPersistente s(n);
        vi raiz = {0};
        vector<vll> vers = {vll(n, 0)};
        for (int k = 0; k < 100; k++) {
            int b = rng() % sz(raiz), i = rng() % n;
            ll v = (ll)(rng() % 21) - 10;
            raiz.push_back(s.add(raiz[b], i, v));
            vll a = vers[b];
            a[i] += v;
            vers.push_back(a);
            int q = rng() % sz(raiz), l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll e = 0;
            for (int x = l; x <= r; x++) e += vers[q][x];
            assert(s.query(raiz[q], l, r) == e);
        }
    }
    // persistente: k-ésimo menor em intervalo
    for (int t = 0; t < 100; t++) {
        int n = 1 + rng() % 30;
        vll a(n);
        for (ll& x : a) x = rng() % 10;
        vll vals = a;
        sort(all(vals)), vals.erase(unique(all(vals)), vals.end());
        SegPersistente s(sz(vals));
        vi raiz = {0};
        for (int i = 0; i < n; i++) {
            int c = lower_bound(all(vals), a[i]) - vals.begin();
            raiz.push_back(s.add(raiz[i], c, 1));
        }
        for (int k = 0; k < 100; k++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            vll b(a.begin() + l, a.begin() + r + 1);
            sort(all(b));
            int j = rng() % sz(b);
            assert(vals[s.kth(raiz[l], raiz[r + 1], j)] == b[j]);
        }
    }
    // merge sort tree
    for (int t = 0; t < 100; t++) {
        int n = 1 + rng() % 30;
        vll a(n);
        for (ll& x : a) x = (ll)(rng() % 21) - 10;
        MergeSortTree m(a);
        for (int k = 0; k < 100; k++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll x = (ll)(rng() % 25) - 12;
            int e = 0;
            for (int i = l; i <= r; i++) e += a[i] <= x;
            assert(m.conta(l, r, x) == e);
        }
    }
    // beats
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 30;
        vll a(n);
        for (ll& x : a) x = rng() % 50;
        SegBeats s(a);
        for (int k = 0; k < 200; k++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            if (rng() % 2) {
                ll x = rng() % 50;
                s.chmin(l, r, x);
                for (int i = l; i <= r; i++) a[i] = min(a[i], x);
            } else {
                ll e = 0, mx = LLONG_MIN;
                for (int i = l; i <= r; i++) e += a[i], mx = max(mx, a[i]);
                assert(s.soma(l, r) == e && s.maximo(l, r) == mx);
            }
        }
    }
}
