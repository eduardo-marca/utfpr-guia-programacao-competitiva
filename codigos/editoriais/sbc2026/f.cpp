#include <bits/stdc++.h>
using namespace std;

// SBC 2026 F (Flor): f crescente com f(f(n)) = 3n. Com p = 3^k <= n < 3p,
// f(n) = n + p até 2p, e depois f(n) = 3(n - p). O(log n).
int main() {
    int n, p = 1;
    cin >> n;
    while (3 * p <= n) p *= 3;
    cout << (n <= 2 * p ? n + p : 3 * (n - p)) << '\n';
}
