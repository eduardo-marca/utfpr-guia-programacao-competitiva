#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long inverso(long long b) {
    long long r = 1;
    for (long long e = MOD - 2; e > 0; e /= 2, b = b * b % MOD)
        if (e % 2 == 1) r = r * b % MOD;
    return r;
}

// Posto por eliminação gaussiana módulo MOD.
int posto(vector<vector<long long>> k) {
    int s = k.size(), p = 0;  // p: quantos pivôs já foram achados
    for (int c = 0; c < s; c++) {
        int i = p;
        while (i < s && k[i][c] == 0) i++;
        if (i == s) continue;
        swap(k[i], k[p]);
        long long inv = inverso(k[p][c]);
        for (i = p + 1; i < s; i++) {
            if (k[i][c] == 0) continue;
            long long f = MOD - k[i][c] * inv % MOD;
            for (int j = c; j < s; j++)
                k[i][j] = (k[i][j] + f * k[p][j]) % MOD;
        }
        p++;
    }
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        // As cópias do vértice v são as linhas ini[v] .. ini[v + 1] - 1.
        vector<int> ini(n + 1);
        for (int v = 0; v < n; v++) {
            int a;
            cin >> a;
            ini[v + 1] = ini[v] + a;
        }

        int s = ini[n];
        vector<vector<long long>> k(s, vector<long long>(s));
        // Um número aleatório para cada cópia de v.
        auto sorteia = [&](int v) {
            vector<long long> x(ini[v + 1] - ini[v]);
            for (long long& y : x) y = rng() % MOD;
            return x;
        };
        while (m--) {
            int u, v;
            cin >> u >> v;
            u--, v--;
            // O bloco da aresta é o produto de dois vetores: tem posto 1,
            // e por isso a aresta só pode ser usada uma vez.
            auto x = sorteia(u), y = sorteia(v);
            for (size_t i = 0; i < x.size(); i++)
                for (size_t j = 0; j < y.size(); j++) {
                    long long z = x[i] * y[j] % MOD;
                    k[ini[u] + i][ini[v] + j] = z;
                    k[ini[v] + j][ini[u] + i] = (MOD - z) % MOD;
                }
        }
        cout << posto(k) / 2 << '\n';
    }
}
