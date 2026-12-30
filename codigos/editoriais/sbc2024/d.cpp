#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// SBC 2024 D (Desafio do Chefão): sequências de subtrações até zero, com
// condição de divisibilidade por 2^b. Matrizes montadas por potências de
// 2. O(log n * 100^3 + m).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1000000007;
    const int K = 100;
    ll n;
    int m;
    cin >> n >> m;
    // qtd[b][a]: magias que tiram a e exigem divisibilidade por 2^b
    vector<vll> qtd(61, vll(K, 0));
    while (m--) {
        int a, b;
        cin >> a >> b;
        qtd[b][a - 1]++;
    }
    for (int b = 1; b <= 60; b++)       // acumula: vale para v2(x) >= b
        for (int a = 0; a < K; a++) qtd[b][a] += qtd[b - 1][a];
    // Estado: (f(x), f(x-1), ..., f(x-99)). Avançar para x + 1 usa só a
    // linha qtd[v2(x + 1)]: o resto da matriz é um deslocamento.
    using Mat = vector<vll>;
    auto passo = [&](Mat a, int v) {    // (matriz do passo v) * a
        vll nova(sz(a[0]), 0);
        for (int i = 0; i < K; i++)
            for (int j = 0; j < sz(nova); j++)
                nova[j] = (nova[j] + qtd[v][i] * a[i][j]) % MOD;
        a.insert(a.begin(), nova);
        a.pop_back();
        return a;
    };
    auto mult = [&](const Mat& a, const Mat& b) {
        Mat c(K, vll(sz(b[0]), 0));
        for (int i = 0; i < K; i++)
            for (int k = 0; k < K; k++)
                if (a[i][k])
                    for (int j = 0; j < sz(b[0]); j++)
                        c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
        return c;
    };
    // meio[k]: avança por x+1, ..., x+2^k-1, com x múltiplo de 2^k
    int bits = 64 - __builtin_clzll(n);
    vector<Mat> meio(bits);
    meio[0] = Mat(K, vll(K, 0));
    for (int i = 0; i < K; i++) meio[0][i][i] = 1;
    for (int k = 1; k < bits; k++)
        meio[k] = mult(meio[k - 1], passo(meio[k - 1], k - 1));
    Mat f(K, vll(1, 0));
    f[0][0] = 1;                        // f(0) = 1; negativos valem 0
    for (int k = bits - 1; k >= 0; k--)
        if (n >> k & 1) f = passo(mult(meio[k], f), k);
    cout << f[0][0] << '\n';
}
