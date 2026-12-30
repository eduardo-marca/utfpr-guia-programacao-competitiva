#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2025 F (Fuzzy Factorization): divide por 2 até sobrar um número a <
// 2^31. Como a >= 2^30, o erro é menor que 2^-30 < 10^-9. O(D^2 + sqrt a),
// com D dígitos.
int main() {
    string s;
    cin >> s;
    vll x;                                         // base 10^9, do maior
    for (int i = sz(s); i > 0; i -= 9)
        x.push_back(stoll(s.substr(max(0, i - 9), min(9, i))));
    reverse(all(x));
    const ll BASE = 1e9;
    int dois = 0;
    auto valor = [&]() {                           // limitado a 2^31
        ll v = 0;
        for (ll a : x) v = min(v * BASE + a, 1LL << 31);
        return v;
    };
    while (valor() >= 1LL << 31) {
        ll resto = 0;
        for (ll& a : x) a += resto * BASE, resto = a % 2, a /= 2;
        dois++;
    }
    ll a = valor();
    map<ll, int> fat;
    if (dois) fat[2] = dois;
    for (ll p = 2; p * p <= a; p++)
        while (a % p == 0) fat[p]++, a /= p;
    if (a > 1) fat[a]++;
    cout << sz(fat) << '\n';
    for (auto [p, e] : fat) cout << p << ' ' << e << '\n';
}
