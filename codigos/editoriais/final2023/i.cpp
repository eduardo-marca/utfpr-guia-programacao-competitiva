#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// Final 2023 I (Inversions): N vezes as inversões de dentro de uma cópia,
// mais os pares de letras em cópias diferentes. O(26 (|S| + 26)).
int main() {
    const ll MOD = 1000000007;
    string s;
    ll n;
    cin >> s >> n;
    vll cont(26, 0);
    ll dentro = 0, entre = 0;
    for (char c : s) {
        for (int x = c - 'a' + 1; x < 26; x++) dentro += cont[x];
        cont[c - 'a']++;
    }
    for (int x = 0; x < 26; x++)
        for (int y = 0; y < x; y++) entre += cont[x] * cont[y];
    // Pares de cópias: n (n - 1) / 2, com a divisão antes do módulo.
    ll a = n, b = n - 1;
    (a % 2 == 0 ? a : b) /= 2;
    ll pares = (a % MOD) * (b % MOD) % MOD;
    cout << (dentro % MOD * (n % MOD) + entre % MOD * pares) % MOD << "\n";
}
