#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2025 F (Frangolino ali na mesa): milanesas esperadas por mesa.
// A chance de estar em cada mesa cai pela metade a cada comando: guarda
// os valores sem esse fator e corrige só a mesa do comando. O(n + q).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1000000007, MEIO = (MOD + 1) / 2;
    int n, q;
    cin >> n >> q;
    // chance de estar em v antes do comando t: c[v] * (1/2)^t
    vll c(n + 1, 0), desde(n + 1, 0), e(n + 1, 0);
    c[1] = 1;
    ll s = 0, meio = 1, dois = 1;      // s: soma de x_t * (1/2)^(t+1)
    auto acerta = [&](int v) {
        e[v] = (e[v] + c[v] * (s - desde[v] + MOD)) % MOD;
        desde[v] = s;
    };
    while (q--) {
        int x;
        cin >> x;
        meio = meio * MEIO % MOD, dois = dois * 2 % MOD;
        s = (s + x * meio) % MOD;      // anota x com chance 1/2
        acerta(x);
        c[x] = (c[x] + dois * MEIO) % MOD;     // vai para x: soma 1/2
    }
    for (int v = 1; v <= n; v++) {
        acerta(v);
        cout << e[v] << '\n';
    }
}
