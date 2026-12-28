#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), vistos(n + 1, 0);  // vistos[v]: quantos v já passaram
    for (int& v : a) cin >> v;

    long long resposta = 1;  // a própria lista A
    for (int r = 0; r < n; r++) {
        // Pares (l, r) com l < r, a[l] != a[r] e a[r - 1] != a[r].
        if (r > 0 && a[r] != a[r - 1]) resposta += r - vistos[a[r]];
        vistos[a[r]]++;
    }
    cout << resposta << '\n';
}
