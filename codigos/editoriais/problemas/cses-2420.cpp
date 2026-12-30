#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
const ull MOD = (1ULL << 61) - 1;  // primo

ull vezes(ull a, ull b) { return (__uint128_t)a * b % MOD; }

int n, m;

struct Fenwick {
    vector<ull> bit;
    Fenwick() : bit(n + 1, 0) {}
    void soma(int i, ull v) {
        for (; i <= n; i += i & -i) bit[i] = (bit[i] + v) % MOD;
    }
    ull prefixo(int i) {
        ull s = 0;
        for (; i > 0; i -= i & -i) s = (s + bit[i]) % MOD;
        return s;
    }
    ull trecho(int a, int b) {
        return (prefixo(b) + MOD - prefixo(a - 1)) % MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> n >> m >> s;
    s = ' ' + s;  // posições a partir de 1

    // Base sorteada, para ninguém preparar um caso contra ela.
    mt19937_64 sorteio(chrono::steady_clock::now().time_since_epoch().count());
    ull base = sorteio() % (MOD - 1000) + 500;
    vector<ull> pot(n + 2, 1);
    for (int i = 1; i <= n + 1; i++) pot[i] = vezes(pot[i - 1], base);

    // ida: letra i vezes base^i; volta: letra i vezes base^(n + 1 - i)
    Fenwick ida, volta;
    auto soma = [&](int i, ull v) {
        ida.soma(i, vezes(v, pot[i]));
        volta.soma(i, vezes(v, pot[n + 1 - i]));
    };
    for (int i = 1; i <= n; i++) soma(i, s[i]);

    while (m--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int k;
            char x;
            cin >> k >> x;
            soma(k, MOD + x - s[k]);  // diferença entre as letras
            s[k] = x;
        } else {
            int a, b;
            cin >> a >> b;
            // Deixa os dois valores com o mesmo expoente inicial.
            ull f = vezes(ida.trecho(a, b), pot[n + 1 - b]);
            ull g = vezes(volta.trecho(a, b), pot[a]);
            cout << (f == g ? "YES" : "NO") << '\n';
        }
    }
}
