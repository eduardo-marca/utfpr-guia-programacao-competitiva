#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    const long long meio = (MOD + 1) / 2;  // inverso de 2

    // q[v]: probabilidade de o valor v NÃO aparecer
    vector<long long> q(2 * n + 1, 1);
    vector<pair<int, int>> pares;  // cartas com faces diferentes
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        if (a == b) {
            q[a] = 0;  // a sempre aparece
        } else {
            q[a] = q[a] * meio % MOD;
            q[b] = q[b] * meio % MOD;
            pares.push_back({min(a, b), max(a, b)});
        }
    }

    // Parcelas como se os valores fossem independentes:
    // soma dos p[v] + (soma dos p[v])^2 - soma dos p[v]^2
    long long soma = 0, quadrados = 0;
    for (int v = 1; v <= 2 * n; v++) {
        long long p = (1 - q[v] + MOD) % MOD;
        soma = (soma + p) % MOD;
        quadrados = (quadrados + p * p) % MOD;
    }
    long long resp = (soma + soma * soma + MOD - quadrados) % MOD;

    // Correção: valores na mesma carta nunca faltam juntos.
    // Cada par de valores conta uma vez, mesmo com cartas repetidas.
    sort(pares.begin(), pares.end());
    pares.erase(unique(pares.begin(), pares.end()), pares.end());
    for (auto [v, w] : pares)
        resp = (resp + MOD - 2 * q[v] * q[w] % MOD) % MOD;

    cout << resp << '\n';
}
