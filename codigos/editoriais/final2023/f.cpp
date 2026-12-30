#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2023 F (Forward and Backward): bases até a raiz de N, testadas uma
// a uma; acima dela, N tem dois dígitos iguais, e a base sai de um divisor.
// O(sqrt(N) log N) no pior caso, e bem menos na prática.
int main() {
    ll n;
    cin >> n;
    vll bases;
    ll b = 2;
    for (; b * b <= n; b++) {
        if (n % b == 0) continue;         // terminaria em zero
        ll inv = 0, x = n;
        // Inverte só a metade de baixo dos dígitos.
        while (x > inv) inv = inv * b + x % b, x /= b;
        if (x == inv || x == inv / b) bases.push_back(b);
    }
    // N = a b + a = a (b + 1), com a < b. Quanto maior a, menor a base.
    for (ll a = b; a >= 1; a--)
        if (n % a == 0 && n / a - 1 >= b && a < n / a - 1)
            bases.push_back(n / a - 1);
    if (bases.empty()) cout << "*";
    for (int i = 0; i < sz(bases); i++) cout << (i ? " " : "") << bases[i];
    cout << "\n";
}
