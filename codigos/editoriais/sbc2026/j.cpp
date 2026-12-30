#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2026 J (Linhas Telefônicas): Dijkstra em que uma linha é uma reta
// num intervalo de vértices. Li Chao com remoção de vértices.
// O(M log^2 N + N log N).
struct Retas {
    static constexpr ll INF = 4e18;
    struct No { ll k = 0, b = INF, val = INF; int e, d; };  // e, d: restantes
    int n;
    vector<No> t;
    Retas(int n) : n(n), t(4 * n) { monta(1, 0, n - 1); }
    void monta(int no, int l, int r) {
        t[no].e = l, t[no].d = r;
        if (l == r) return;
        int m = (l + r) / 2;
        monta(2 * no, l, m), monta(2 * no + 1, m + 1, r);
    }
    static ll em(ll k, ll b, ll x) { return b == INF ? INF : k * x + b; }
    // melhor valor num vértice que ainda não saiu: a reta do nó num dos
    // extremos restantes, ou algo dos filhos
    void recalcula(int no, int l, int r) {
        No& a = t[no];
        if (a.e > a.d) { a.val = INF; return; }    // todos saíram
        a.val = em(a.k, a.b, a.k >= 0 ? a.e : a.d);
        if (l < r) a.val = min({a.val, t[2 * no].val, t[2 * no + 1].val});
    }
    void add(int no, int l, int r, int x, int y, ll k, ll b) {
        if (y < l || r < x || t[no].e > t[no].d) return;
        int m = (l + r) / 2;
        if (x <= l && r <= y) {
            if (em(k, b, m) < em(t[no].k, t[no].b, m))
                swap(k, t[no].k), swap(b, t[no].b);
            if (l < r && b != INF) {               // a perdedora desce
                if (em(k, b, l) < em(t[no].k, t[no].b, l))
                    add(2 * no, l, m, x, y, k, b);
                else if (em(k, b, r) < em(t[no].k, t[no].b, r))
                    add(2 * no + 1, m + 1, r, x, y, k, b);
            }
        } else {
            add(2 * no, l, m, x, y, k, b);
            add(2 * no + 1, m + 1, r, x, y, k, b);
        }
        recalcula(no, l, r);
    }
    int acha(ll alvo) {                            // vértice que vale alvo
        int no = 1, l = 0, r = n - 1;
        while (true) {
            No& a = t[no];
            int x = a.k >= 0 ? a.e : a.d;
            if (em(a.k, a.b, x) == alvo) return x;
            int m = (l + r) / 2;
            if (t[2 * no].val == alvo) no = 2 * no, r = m;
            else no = 2 * no + 1, l = m + 1;
        }
    }
    void remove(int no, int l, int r, int x) {
        if (l == r) {
            t[no].e = l + 1;                       // vazio: e > d
        } else {
            int m = (l + r) / 2;
            if (x <= m) remove(2 * no, l, m, x);
            else remove(2 * no + 1, m + 1, r, x);
            No &a = t[2 * no], &b = t[2 * no + 1];
            t[no].e = a.e <= a.d ? a.e : b.e;
            t[no].d = b.e <= b.d ? b.d : a.d;
        }
        recalcula(no, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    struct Linha { int l, r; ll x, k; };
    vector<vector<Linha>> linhas(n);
    while (m--) {
        int u, l, r;
        ll x, k;
        cin >> u >> l >> r >> x >> k;
        linhas[u - 1].push_back({l - 1, r - 1, x, k});
    }
    Retas t(n);
    vll dist(n, Retas::INF);
    t.add(1, 0, n - 1, 0, 0, 0, 0);                // origem, distância 0
    while (t.t[1].val < Retas::INF) {
        ll d = t.t[1].val;
        int u = t.acha(d);
        dist[u] = d;
        t.remove(1, 0, n - 1, u);
        for (auto& [l, r, x, k] : linhas[u])
            t.add(1, 0, n - 1, l, r, k, d + x - l * k);
    }
    a--, b--;
    bool ok = max(dist[a], dist[b]) < Retas::INF;
    cout << (ok ? dist[a] + dist[b] : -1) << '\n';
}
