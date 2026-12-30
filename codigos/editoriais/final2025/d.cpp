#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()

// Final 2025 D (Displaying Decimals): a parte inteira é contada por faixas,
// e a decimal só depende do denominador reduzido. Möbius sobre os
// divisores. O(V log^2 V), com V = 10^5.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int V = 100000;
    const ll MOD = 998244353;
    int n;
    cin >> n;
    vll qtd(V + 1, 0), mult(V + 1, 0);             // mult[d]: múltiplos de d
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        qtd[a]++;
    }
    vll pre(V + 1, 0);
    vector<vi> divs(V + 1);
    vi mu(V + 1, 0), phi(V + 1), primo(V + 1, 0);  // primo: menor fator
    mu[1] = 1;
    iota(all(phi), 0);
    for (int d = 1; d <= V; d++) {
        pre[d] = pre[d - 1] + qtd[d];
        bool p = d > 1 && !primo[d];
        for (int m = d; m <= V; m += d) {
            divs[m].push_back(d);
            mult[d] += qtd[m];
            if (m > d) mu[m] -= mu[d];
            if (p) phi[m] -= phi[m] / d;
            if (p && !primo[m]) primo[m] = d;
        }
    }
    auto ordem = [&](int q) {                      // menor t: 10^t = 1 (mod q)
        int t = phi[q];
        for (int x = phi[q]; x > 1; x /= primo[x]) {
            ll b = 10, r = 1;
            for (int e = t / primo[x]; e; e /= 2, b = b * b % q)
                if (e & 1) r = r * b % q;
            if (r % q == 1) t /= primo[x];
        }
        return t;
    };
    vi casas(V + 1, 0);                            // casas decimais de 1/q
    for (int q = 2; q <= V; q++) {
        int r = q, dois = 0, cinco = 0;
        while (r % 2 == 0) r /= 2, dois++;
        while (r % 5 == 0) r /= 5, cinco++;
        casas[q] = max(dois, cinco) + (r > 1 ? ordem(r) : 0);
    }
    ll total = 0;
    for (int b = 1; b <= V; b++) {                 // b: denominador
        if (!qtd[b]) continue;
        ll s = n;                                  // dígitos da parte inteira
        for (ll m = 10LL * b; m <= V; m *= 10) s += n - pre[m - 1];
        for (int q : divs[b]) {
            ll c = 0;                              // quantos têm mdc = b / q
            for (int d : divs[q])
                if (mu[d]) c += mu[d] * mult[b / q * d];
            s = (s + c * casas[q]) % MOD;
        }
        total = (total + s * qtd[b]) % MOD;
    }
    ll inv = 1, base = (ll)n * n % MOD;            // divide por n^2
    for (int e = MOD - 2; e; e /= 2, base = base * base % MOD)
        if (e & 1) inv = inv * base % MOD;
    cout << total * inv % MOD << '\n';
}
