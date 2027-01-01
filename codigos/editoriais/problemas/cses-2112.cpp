#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998'244'353;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e /= 2, b = b * b % MOD)
        if (e % 2 == 1) r = r * b % MOD;
    return r;
}

// Transformada no próprio vetor. O tamanho é potência de 2.
void ntt(vector<long long>& a, bool volta) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {  // ordem dos bits invertidos
        int bit = n / 2;
        for (; j & bit; bit /= 2) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int tam = 2; tam <= n; tam *= 2) {
        long long w = potencia(3, (MOD - 1) / tam);
        if (volta) w = potencia(w, MOD - 2);
        vector<long long> pot(tam / 2, 1);
        for (int k = 1; k < tam / 2; k++) pot[k] = pot[k - 1] * w % MOD;
        for (int i = 0; i < n; i += tam)
            for (int k = 0; k < tam / 2; k++) {
                long long x = a[i + k];
                long long y = a[i + k + tam / 2] * pot[k] % MOD;
                a[i + k] = x + y < MOD ? x + y : x + y - MOD;
                a[i + k + tam / 2] = x - y >= 0 ? x - y : x - y + MOD;
            }
    }
    if (volta) {
        long long inverso = potencia(n, MOD - 2);
        for (auto& x : a) x = x * inverso % MOD;
    }
}

vector<long long> multiplica(vector<long long> a, vector<long long> b) {
    int tam = a.size() + b.size() - 1, n = 1;
    while (n < tam) n *= 2;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(tam);
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) {
        a[i] = s[i] - '0';
        b[n - 1 - i] = s[i] - '0';  // o mesmo texto, de trás para frente
    }
    vector<long long> c = multiplica(a, b);
    for (int k = 1; k < n; k++) cout << c[n - 1 + k] << ' ';
    cout << '\n';
}
