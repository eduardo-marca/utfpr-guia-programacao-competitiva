#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (long long& v : a) cin >> v;

    // dif[l][r]: pontos de quem joga menos os do outro, no trecho [l, r]
    vector<vector<long long>> dif(n, vector<long long>(n));
    for (int l = n - 1; l >= 0; l--) {
        dif[l][l] = a[l];
        for (int r = l + 1; r < n; r++)
            dif[l][r] = max(a[l] - dif[l + 1][r], a[r] - dif[l][r - 1]);
    }
    cout << dif[0][n - 1] << '\n';
}
