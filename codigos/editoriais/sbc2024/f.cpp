#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// SBC 2024 F (Frações Contínuas): numerador de p_n, com
// p_n = 1 / (1 + p_(n-1)). O(n).
int main() {
    int n;
    cin >> n;
    ll a = 1, b = 1;                   // p_0 = 1/1
    while (n--) {                      // 1 / (1 + a/b) = b / (a + b)
        ll c = a + b;
        a = b, b = c;
    }
    cout << a << '\n';
}
