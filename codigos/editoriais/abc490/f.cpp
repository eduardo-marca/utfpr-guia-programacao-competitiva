#include <bits/stdc++.h>
using namespace std;

// d[i]: quanto a luz i precisa avançar. Devolve o mínimo de operações, ou
// -1 se for impossível.
int resolve(int n, int k, const vector<int>& d) {
    // x[i]: operações que começam na luz i, módulo 8. Vale
    // x[i] - x[i - k] = d[i] - d[i - 1], o que liga as luzes em g ciclos.
    const int g = gcd(n, k), INF = 1e9;
    vector<int> x(n, 0);
    vector<int> dp(8, INF);  // dp[s]: menor custo com soma dos t igual a s
    dp[0] = 0;
    for (int r = 0; r < g; r++) {
        // Percorre o ciclo de r supondo x[r] = 0.
        vector<int> qtd(8, 0);  // quantos x do ciclo têm cada valor
        int i = r;
        do {
            qtd[x[i]]++;
            int j = (i + k) % n;
            int prox = (x[i] + d[j] - d[(j + n - 1) % n] + 8) % 8;
            if (j == r && prox != 0) return -1;  // o ciclo não fecha
            x[j] = prox;
            i = j;
        } while (i != r);

        // Somar t a todos os x do ciclo também resolve as diferenças.
        vector<int> novo(8, INF);
        for (int t = 0; t < 8; t++) {
            int custo = 0;
            for (int v = 0; v < 8; v++) custo += qtd[v] * ((v + t) % 8);
            for (int s = 0; s < 8; s++)
                novo[(s + t) % 8] = min(novo[(s + t) % 8], dp[s] + custo);
        }
        dp = novo;
    }

    // Falta uma equação: x[0] + ... + x[k - 1] = d[k - 1]. Essa janela tem
    // k / g luzes de cada ciclo.
    int base = 0;
    for (int i = 0; i < k; i++) base = (base + x[i]) % 8;
    int melhor = INF;
    for (int s = 0; s < 8; s++)
        if ((base + (long long)(k / g) * s) % 8 == d[k - 1])
            melhor = min(melhor, dp[s]);
    return melhor >= INF ? -1 : melhor;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> d(n);
    for (int& v : d) cin >> v;  // primeiro lê a cor atual
    for (int& v : d) {
        int b;
        cin >> b;
        v = (b - v + 8) % 8;
    }
    cout << resolve(n, k, d) << '\n';
}
