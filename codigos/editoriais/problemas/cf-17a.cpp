#include <bits/stdc++.h>
using namespace std;

bool ehPrimo(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int main() {
    int n, k;
    cin >> n >> k;
    int total = 0, anterior = 2;
    for (int p = 3; anterior + p + 1 <= n; p++) {
        if (!ehPrimo(p)) continue;
        if (ehPrimo(anterior + p + 1)) total++;
        anterior = p;
    }
    cout << (total >= k ? "YES" : "NO") << '\n';
}
