#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 998244353;  // 119 * 2^23 + 1, com raiz primitiva 3

ll potencia(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e /= 2, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

// Transformada numérica; o tamanho de a é uma potência de 2.
void ntt(vector<ll>& a, bool inversa) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n / 2;
        for (; j & bit; bit /= 2) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    vector<ll> w(max(1, n / 2), 1);  // potências da raiz da etapa atual
    for (int len = 2; len <= n; len *= 2) {
        int meio = len / 2;
        ll raiz = potencia(3, (MOD - 1) / len);
        if (inversa) raiz = potencia(raiz, MOD - 2);
        for (int j = 1; j < meio; j++) w[j] = w[j - 1] * raiz % MOD;
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < meio; j++) {
                ll u = a[i + j], v = a[i + j + meio] * w[j] % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + meio] = u >= v ? u - v : u - v + MOD;
            }
    }
    if (inversa) {
        ll inv_n = potencia(n, MOD - 2);
        for (ll& x : a) x = x * inv_n % MOD;
    }
}

vector<ll> multiplica(vector<ll> a, vector<ll> b) {
    int m = a.size() + b.size() - 1, n = 1;
    while (n < m) n *= 2;
    a.resize(n), b.resize(n);
    ntt(a, false), ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(m);
    return a;
}

// Coeficiente de z^acertos em z (z + 1) ... (z + n - 1), dividido por n!.
ll probabilidade(int n, int acertos) {
    vector<ll> fat(n + 1, 1), inv_fat(n + 1, 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;
    inv_fat[n] = potencia(fat[n], MOD - 2);
    for (int i = n; i >= 1; i--) inv_fat[i - 1] = inv_fat[i] * i % MOD;

    // Coeficientes de f(z + c), a partir dos de f(z).
    auto desloca = [&](const vector<ll>& f, ll c) {
        int g = f.size() - 1;
        vector<ll> p(g + 1), q(g + 1);
        ll pot = 1;  // c^i
        for (int i = 0; i <= g; i++) {
            p[g - i] = f[i] * fat[i] % MOD;  // invertido
            q[i] = pot * inv_fat[i] % MOD;
            pot = pot * c % MOD;
        }
        vector<ll> r = multiplica(p, q), h(g + 1);
        for (int j = 0; j <= g; j++) h[j] = r[g - j] * inv_fat[j] % MOD;
        return h;
    };

    // f = z (z + 1) ... (z + m - 1). Lemos os bits de n do mais alto para
    // o mais baixo: cada um dobra m e, se for 1, acrescenta um fator.
    vector<ll> f = {1};
    int m = 0;
    for (int bit = 19; bit >= 0; bit--) {
        if (m > 0) f = multiplica(f, desloca(f, m));
        m *= 2;
        if (n >> bit & 1) {
            f.push_back(0);  // multiplica por (z + m)
            for (int i = m + 1; i >= 0; i--)
                f[i] = (f[i] * m + (i > 0 ? f[i - 1] : 0)) % MOD;
            m++;
        }
    }
    return f[acertos] * inv_fat[n] % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    int acertos = 2 * n - k;  // k = n + erros = n + (n - acertos)
    // A última carta nova é sempre um acerto, então acertos >= 1.
    cout << (acertos >= 1 ? probabilidade(n, acertos) : 0) << '\n';
}
