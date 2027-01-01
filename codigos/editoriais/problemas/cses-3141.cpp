#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int B = 18;  // 2^18 > 200000

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> f(1 << B);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        f[a]++;
    }
    // Agora f[k] = quantos elementos têm todos os bits de k.
    for (int b = 0; b < B; b++) {
        for (int k = 0; k < (1 << B); k++) {
            if (!(k >> b & 1)) f[k] += f[k | 1 << b];
        }
    }
    vector<int> pot(n + 1, 1);
    for (int i = 1; i <= n; i++) pot[i] = 2 * pot[i - 1] % MOD;
    // f[k] = subconjuntos não vazios cujo AND contém os bits de k.
    for (int& v : f) v = (pot[v] - 1 + MOD) % MOD;
    // Desfaz a soma: sobram os que têm AND exatamente k.
    for (int b = 0; b < B; b++) {
        for (int k = 0; k < (1 << B); k++) {
            if (!(k >> b & 1)) f[k] = (f[k] - f[k | 1 << b] + MOD) % MOD;
        }
    }
    for (int k = 0; k <= n; k++) cout << f[k] << ' ';
    cout << '\n';
}
