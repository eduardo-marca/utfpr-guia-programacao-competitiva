#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long y, x;  // linha e coluna
        cin >> y >> x;
        long long k = max(y, x);         // camada
        long long canto = k * k - k + 1;  // valor em (k, k)
        // Camada par cresce para a esquerda; ímpar, para cima
        if (k % 2 == 0) cout << canto + (y - x) << '\n';
        else cout << canto + (x - y) << '\n';
    }
}
