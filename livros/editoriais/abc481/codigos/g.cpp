#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Poli = vector<ll>;
const ll MOD = 998244353;

ll potencia(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

void ntt(Poli& a, bool inversa) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    Poli w(max(1, n / 2));
    for (int len = 2; len <= n; len *= 2) {
        ll raiz = potencia(3, (MOD - 1) / len);
        if (inversa) raiz = potencia(raiz, MOD - 2);
        w[0] = 1;
        for (int j = 1; j < len / 2; j++) w[j] = w[j - 1] * raiz % MOD;
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * w[j] % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u >= v ? u - v : u - v + MOD;
            }
    }
    if (inversa) {
        ll ni = potencia(n, MOD - 2);
        for (ll& x : a) x = x * ni % MOD;
    }
}

Poli multiplica(Poli a, Poli b) {
    int tam = a.size() + b.size() - 1;
    if (min(a.size(), b.size()) <= 32) {  // pequeno: conta direta
        Poli c(tam);
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = 0; j < b.size(); j++)
                c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
        return c;
    }
    int n = 1;
    while (n < tam) n *= 2;
    a.resize(n), b.resize(n);
    ntt(a, false), ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(tam);
    return a;
}

// Representa x^p * (1+x)^q * resto(x).
struct Termo {
    int p, q;
    Poli resto;
};

struct Solucao {
    vector<Termo> folhas;  // um termo por faixa de limites t
    Poli fat, inv;         // fatoriais e seus inversos

    Poli binomio(int e) {  // (1+x)^e
        Poli b(e + 1);
        for (int i = 0; i <= e; i++)
            b[i] = fat[e] * inv[i] % MOD * inv[e - i] % MOD;
        return b;
    }

    // Reescreve o termo com expoentes menores, passando a sobra ao resto.
    void baixa(Termo& t, int p, int q) {
        if (t.q > q) t.resto = multiplica(move(t.resto), binomio(t.q - q));
        t.resto.insert(t.resto.begin(), t.p - p, 0);
        t.p = p, t.q = q;
    }

    Termo soma(int l, int r) {  // soma das folhas em [l, r)
        if (r - l == 1) return folhas[l];
        int m = (l + r) / 2;
        Termo a = soma(l, m), b = soma(m, r);
        int p = min(a.p, b.p), q = min(a.q, b.q);
        baixa(a, p, q), baixa(b, p, q);
        if (a.resto.size() < b.resto.size()) swap(a, b);
        for (size_t i = 0; i < b.resto.size(); i++)
            a.resto[i] = (a.resto[i] + b.resto[i]) % MOD;
        return a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, bool>> eventos;  // (tamanho, é um B?)
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        eventos.push_back({a, false});
        eventos.push_back({b, true});
    }
    sort(eventos.begin(), eventos.end());

    Solucao s;
    s.fat.assign(n + 1, 1), s.inv.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) s.fat[i] = s.fat[i - 1] * i % MOD;
    s.inv[n] = potencia(s.fat[n], MOD - 2);
    for (int i = n; i > 0; i--) s.inv[i - 1] = s.inv[i] * i % MOD;
    Poli dois(n + 1, 1);
    for (int i = 1; i <= n; i++) dois[i] = dois[i - 1] * 2 % MOD;

    // Entre dois eventos vizinhos, p panquecas são <= t com certeza e q
    // dependem da moeda.
    int p = 0, q = 0, anterior = 0;
    for (auto [valor, ehB] : eventos) {
        ll peso = (valor - anterior) * dois[n - q] % MOD;
        s.folhas.push_back({p, q, {peso}});
        if (ehB) p++, q--;
        else q++;
        anterior = valor;
    }

    Termo total = s.soma(0, s.folhas.size());
    s.baixa(total, 0, 0);
    total.resto.resize(n);
    ll acumulado = 0;
    for (int k = 1; k <= n; k++) {  // contagem < k: soma de prefixo
        acumulado = (acumulado + total.resto[k - 1]) % MOD;
        cout << acumulado << '\n';
    }
}
