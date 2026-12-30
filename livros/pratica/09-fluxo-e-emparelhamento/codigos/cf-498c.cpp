// Codeforces 498C (Array and Operations): uma operação escolhe um par
// bom (i, j), com i + j ímpar, e um v > 1 que divide a[i] e a[j], e
// divide os dois por v. Máximo de operações: cada operação pode usar um
// primo só; para cada primo p, fluxo máximo de índices ímpares para
// pares, com capacidade = expoente de p. O(primos * fluxo).
// Cole aqui o Dinic da apostila (dinic.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/dinic.cpp"

int main() {
    int n, m;
    cin >> n >> m;
    vll a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<pii> bons(m);
    for (auto& [i, j] : bons) {
        cin >> i >> j;
        if (i % 2 == 0) swap(i, j);         // i ímpar, j par
    }
    set<ll> primos;                         // primos de algum a[i]
    for (int i = 1; i <= n; i++) {
        ll x = a[i];
        for (ll p = 2; p * p <= x; p++)
            if (x % p == 0) {
                primos.insert(p);
                while (x % p == 0) x /= p;
            }
        if (x > 1) primos.insert(x);
    }
    auto expoente = [](ll x, ll p) {
        int e = 0;
        while (x % p == 0) x /= p, e++;
        return e;
    };
    ll total = 0;
    for (ll p : primos) {
        Dinic d(n + 2);
        int s = 0, t = n + 1;
        for (int i = 1; i <= n; i++) {
            int e = expoente(a[i], p);
            if (e == 0) continue;
            if (i % 2) d.add(s, i, e);
            else d.add(i, t, e);
        }
        for (auto [i, j] : bons) d.add(i, j, 100);   // "infinito"
        total += d.maxflow(s, t);
    }
    cout << total << '\n';
}
