#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()

// Final 2026 B (Between Two Cameras): ordena pelos ângulos da primeira
// câmera e soma os produtos dos pares fora de ordem na segunda. O(N log N).

// Árvore de Fenwick (BIT): soma de prefixo com atualização pontual.
// Interface com índices a partir de 0; internamente usa 1..n.
// add e soma em O(log n); construção O(n log n).
struct Fenwick {
    int n;
    vll t;
    Fenwick(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) {             // a[i] += v
        for (i++; i <= n; i += i & -i) t[i] += v;
    }
    ll soma(int i) {                    // a[0] + ... + a[i-1]
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    ll soma(int l, int r) { return soma(r + 1) - soma(l); }  // a[l..r]
    // Menor i com a[0] + ... + a[i] >= k (valores não negativos);
    // devolve n se não existir. O(log n).
    int lower_bound(ll k) {
        int pos = 0;
        for (int pw = 1 << __lg(max(n, 1)); pw > 0; pw >>= 1)
            if (pos + pw <= n && t[pos + pw] < k) pos += pw, k -= t[pos];
        return pos;                     // já convertido para índice 0
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll d;
    cin >> n >> d;
    vector<array<ll, 3>> g(n);
    for (auto& [x, y, w] : g) cin >> x >> y >> w;
    // Tangentes y/x e y/(d-x), comparadas em cruz: até 10^18.
    vi e(n), f(n), pos(n);
    iota(all(e), 0), iota(all(f), 0);
    sort(all(e), [&](int i, int j) {
        return g[i][1] * g[j][0] < g[j][1] * g[i][0];
    });
    sort(all(f), [&](int i, int j) {
        return g[i][1] * (d - g[j][0]) < g[j][1] * (d - g[i][0]);
    });
    for (int i = 0; i < n; i++) pos[f[i]] = i;
    Fenwick bit(n);
    ll total = 0, vistos = 0;
    for (int i : e) {
        // Quem veio antes na primeira e vem depois na segunda.
        total += g[i][2] * (vistos - bit.soma(pos[i]));
        bit.add(pos[i], g[i][2]);
        vistos += g[i][2];
    }
    cout << total << "\n";
}
