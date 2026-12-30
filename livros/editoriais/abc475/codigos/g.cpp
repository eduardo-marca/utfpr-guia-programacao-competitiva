#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const vector<int> PRIMOS = {2,  3,  5,  7,  11, 13, 17, 19,
                            23, 29, 31, 37, 41, 43, 47};

// Melhor número até n em que o expoente do primo p é no máximo teto.
struct Busca {
    ll n;
    int p, teto;
    ll melhor = 1;
    int divisores = 1;

    // x usa só os primos antes de PRIMOS[i] e tem d divisores. O próximo
    // expoente é no máximo lim.
    void dfs(size_t i, ll x, int d, int lim) {
        if (d > divisores) divisores = d, melhor = x;
        if (i == PRIMOS.size() || lim == 0) return;
        ll q = PRIMOS[i];
        int maximo = q == p ? min(lim, teto) : lim;
        for (int e = 0; e <= maximo; e++) {
            // O expoente de p não limita os dos primos seguintes.
            dfs(i + 1, x, d * (e + 1), q == p ? lim : e);
            if (x > n / q) break;  // x * q passaria de n
            x *= q;
        }
    }
};

int main() {
    int t;
    cin >> t;
    while (t--) {
        ll n, d;
        cin >> n >> d;
        ll melhor = 1;
        int divisores = 1;
        auto tenta = [&](int p, int teto) {
            Busca b{n, p, teto};
            b.dfs(0, 1, 1, 60);
            if (b.divisores > divisores)
                divisores = b.divisores, melhor = b.melhor;
        };
        // x não é múltiplo de d se algum primo p de d tem, em x, expoente
        // menor que em d. Testamos cada p.
        for (int p : PRIMOS) {
            int e = 0;
            while (d % p == 0) d /= p, e++;
            if (e > 0) tenta(p, e - 1);
        }
        // Sobrou um primo maior que 47: basta não usá-lo, sem restrição.
        if (d > 1) tenta(0, 0);
        cout << melhor << '\n';
    }
}
