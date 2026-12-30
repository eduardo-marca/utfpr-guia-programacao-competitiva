#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

// Final 2026 C (Clumsy Courier): as linhas e as colunas são independentes.
// Uma DP conta os caminhos em cada eixo, e um binomial intercala os dois.
// O(R (R + U) + C (C + L)).
const ll MOD = 998244353;

ll potencia(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

// Caminhos de 1 a n, sem sair de [1, n], com k passos para trás.
ll eixo(int n, int k) {
    vi f(n + 2, 0), g(n + 2, 0);
    f[1] = 1;
    for (int passo = 0; passo < n - 1 + 2 * k; passo++) {
        for (int i = 1; i <= n; i++) {
            g[i] = f[i - 1] + f[i + 1];
            if (g[i] >= MOD) g[i] -= MOD;
        }
        swap(f, g);
    }
    return f[n];
}

int main() {
    int r, c, u, l;
    cin >> r >> c >> u >> l;
    int a = r - 1 + 2 * u, b = c - 1 + 2 * l;      // passos em cada eixo
    vll fat(a + b + 1, 1);
    for (int i = 1; i <= a + b; i++) fat[i] = fat[i - 1] * i % MOD;
    ll binom = fat[a + b] * potencia(fat[a] * fat[b], MOD - 2) % MOD;
    cout << binom * eixo(r, u) % MOD * eixo(c, l) % MOD << "\n";
}
