#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;

// SBC 2023 E (Extraindo Pólen): quanto coleta a abelha k. Agrupa as
// flores pela quantidade de pólen, da maior para a menor.
// O(n + F), com F = 10^6.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int F = 1000000;
    int n;
    ll k;
    cin >> n >> k;
    vi qtd(F + 1, 0);
    for (int i = 0; i < n; i++) {
        int f;
        cin >> f;
        qtd[f]++;
    }
    int resp = 0;                      // sobrou abelha: não há mais pólen
    for (int p = F; p > 0; p--) {
        int soma = 0;
        for (int x = p; x > 0; x /= 10) soma += x % 10;
        if (k <= qtd[p]) {
            resp = soma;
            break;
        }
        k -= qtd[p];
        qtd[p - soma] += qtd[p];
    }
    cout << resp << '\n';
}
