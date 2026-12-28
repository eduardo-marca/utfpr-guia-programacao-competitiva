#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const ll MOD = 998244353;
    const int MAX = 5000;

    // ladrilhos[m]: modos de cortar m posições em pedaços de 2 e de 3.
    vector<ll> ladrilhos(MAX + 1, 0);
    ladrilhos[0] = 1;
    for (int m = 2; m <= MAX; m++) {
        ladrilhos[m] = ladrilhos[m - 2];
        if (m >= 3) ladrilhos[m] += ladrilhos[m - 3];
        ladrilhos[m] %= MOD;
    }

    // bell[m]: partições de um conjunto de m elementos (triângulo de Bell).
    vector<ll> bell(MAX + 1), linha = {1};
    bell[0] = 1;
    for (int m = 1; m <= MAX; m++) {
        bell[m] = linha.back();
        vector<ll> prox = {linha.back()};
        for (ll x : linha) prox.push_back((prox.back() + x) % MOD);
        linha = prox;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        ll modos = 1;
        int custo = n;
        int sozinhos[2] = {0, 0};  // trechos de tamanho 1, por caractere
        for (int i = 0; i < n;) {
            int j = i + 1;  // [i, j) é um trecho alternado maximal
            while (j < n && s[j] != s[j - 1]) j++;
            if (j - i == 1) {
                sozinhos[s[i] - '0']++;
            } else {
                custo += j - i;
                modos = modos * ladrilhos[j - i] % MOD;
            }
            i = j;
        }
        modos = modos * bell[sozinhos[0]] % MOD;
        modos = modos * bell[sozinhos[1]] % MOD;
        cout << custo << ' ' << modos << '\n';
    }
}
