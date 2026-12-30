#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

// SBC 2024 I (Ingredientes Alergênicos): 2^(comidas coprimas com x).
// Conta as comidas com um crivo de múltiplos e a função de Möbius.
// O(V log V), com V = 10^6.

// Função de Möbius e somas com floor(n / i).
// (1) mu[0..n] num crivo linear, O(n): mu(1) = 1, mu(x) = 0 se x tem
//     fator quadrado, senão (-1)^(número de primos de x).
vi crivo_mu(int n) {
    vi mu(n + 1, 0), primos;
    vector<bool> comp(n + 1, false);
    if (n >= 1) mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!comp[i]) primos.push_back(i), mu[i] = -1;
        for (int p : primos) {
            if ((ll)i * p > n) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }   // p^2 divide
            mu[i * p] = -mu[i];
        }
    }
    return mu;
}
// (2) Blocos de floor(n / i): para i em [1, n] há só O(sqrt n) valores
//     distintos de q = n / i; f(l, r, q) é chamada para cada bloco
//     [l, r] em que n / i = q.
template <class F> void blocos(ll n, F f) {
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        f(l, r, n / l);
    }
}
// (3) Exemplos. Soma de d(i) (número de divisores) para i <= n, que é
//     a soma de floor(n / d): O(sqrt n).
ll soma_num_divisores(ll n) {
    ll s = 0;
    blocos(n, [&](ll l, ll r, ll q) { s += (r - l + 1) * q; });
    return s;
}
// Pares (x, y) com 1 <= x, y <= n e mdc(x, y) = 1, por inversão de
// Möbius: soma de mu(d) floor(n/d)^2. pre: somas de prefixo de mu até
// n. O(sqrt n) depois do crivo.
ll pares_coprimos(ll n, const vll& pre) {
    ll s = 0;
    blocos(n, [&](ll l, ll r, ll q) { s += (pre[r] - pre[l - 1]) * q * q; });
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int V = 1000000, MOD = 1000000007;
    int n, q;
    cin >> n;
    vi qtd(V + 1, 0), coprimas(V + 1, 0), pot(n + 1, 1), mu = crivo_mu(V);
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        qtd[v]++;
        pot[i + 1] = 2 * pot[i] % MOD;
    }
    for (int d = 1; d <= V; d++) {
        if (mu[d] == 0) continue;
        int multiplos = 0;             // comidas divisíveis por d
        for (int k = d; k <= V; k += d) multiplos += qtd[k];
        if (multiplos == 0) continue;
        for (int k = d; k <= V; k += d) coprimas[k] += mu[d] * multiplos;
    }
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        cout << pot[coprimas[x]] << '\n';
    }
}
