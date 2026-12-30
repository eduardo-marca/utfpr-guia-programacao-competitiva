#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

struct DSU {
    vector<int> pai;  // pai[raiz] = -tamanho
    DSU(int n) : pai(n, -1) {}
    int raiz(int x) { return pai[x] < 0 ? x : pai[x] = raiz(pai[x]); }
    void une(int a, int b) {
        a = raiz(a), b = raiz(b);
        if (a == b) return;
        if (pai[a] > pai[b]) swap(a, b);
        pai[a] += pai[b];
        pai[b] = a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string s;
    cin >> n >> m >> s;
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        dsu.une(a - 1, b - 1);
    }

    vector<long long> fat(n + 1, 1), inv_fat(n + 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;
    inv_fat[n] = potencia(fat[n], MOD - 2);
    for (int i = n; i > 0; i--) inv_fat[i - 1] = inv_fat[i] * i % MOD;

    // qtd[r][c]: quantas letras c há na componente de raiz r
    vector<array<int, 26>> qtd(n, array<int, 26>{});
    for (int i = 0; i < n; i++) qtd[dsu.raiz(i)][s[i] - 'a']++;

    long long resp = 1;
    bool repete = false;  // alguma componente tem duas letras iguais?
    for (int r = 0; r < n; r++) {
        if (dsu.raiz(r) != r) continue;
        // Anagramas da componente: tam! / (qtd_a! * qtd_b! * ...)
        int tam = 0;
        for (int c : qtd[r]) {
            tam += c;
            resp = resp * inv_fat[c] % MOD;
            if (c >= 2) repete = true;
        }
        resp = resp * fat[tam] % MOD;
    }
    // Sem repetição, só valem as permutações pares: a metade.
    if (!repete) resp = resp * ((MOD + 1) / 2) % MOD;
    cout << resp << '\n';
}
