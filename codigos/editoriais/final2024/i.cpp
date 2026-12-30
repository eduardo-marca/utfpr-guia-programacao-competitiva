#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2024 I (Inversion Insight): K-ésima permutação por (inversões,
// ordem lexicográfica). f(m, k) = permutações de m elementos com k
// inversões, limitado a 5e18. O(N k), com k pequeno quando N é grande.
int main() {
    int n;
    ll id;
    cin >> n >> id;
    const ll LIM = 5e18;
    const int MAX = 200;                           // inversões possíveis
    // linha m a partir da m-1: f(m, k) = soma de f(m-1, k-c), 0 <= c < m
    auto linha = [&](const vll& a, int m) {
        vll r(sz(a));
        for (int k = 0; k < sz(a); k++) {
            __int128 s = 0;
            if (k) s = (__int128)r[k - 1] + a[k];
            else s = a[0];
            if (k >= m) s -= a[k - m];
            r[k] = min<__int128>(s, LIM);
        }
        return r;
    };
    vll f(MAX, 0);
    f[0] = 1;
    for (int m = 1; m <= n; m++) f = linha(f, m);
    int k = 0;
    while (id > f[k]) id -= f[k++];                // inversões da resposta
    vector<vll> g(n + 1);                          // agora só as colunas 0..k
    g[0].assign(k + 1, 0), g[0][0] = 1;
    for (int m = 1; m <= n; m++) g[m] = linha(g[m - 1], m);
    vi resto(n);                                   // decrescente
    for (int i = 0; i < n; i++) resto[i] = n - i;
    for (int m = n; m >= 1; m--) {
        int c = 0;                                 // c menores ficam depois
        while (id > g[m - 1][k - c]) id -= g[m - 1][k - c++];
        k -= c;
        cout << resto[m - 1 - c] << ' ';
        resto.erase(resto.begin() + m - 1 - c);
    }
    cout << '\n';
}
