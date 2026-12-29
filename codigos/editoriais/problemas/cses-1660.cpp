#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (int& v : a) cin >> v;

    long long soma = 0;  // soma de a[l..r]
    int l = 0, trechos = 0;
    for (int r = 0; r < n; r++) {
        soma += a[r];
        while (soma > x) soma -= a[l++];  // tira do começo até caber
        if (soma == x) trechos++;
    }
    cout << trechos << '\n';
}
