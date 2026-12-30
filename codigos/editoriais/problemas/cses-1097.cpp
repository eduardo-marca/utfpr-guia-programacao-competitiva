#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n);
    for (auto& v : x) cin >> v;
    long long total = accumulate(x.begin(), x.end(), 0LL);

    // dif[r], para o l atual: na lista x[l..r], quantos pontos a mais
    // faz quem joga primeiro.
    vector<long long> dif(n);
    for (int l = n - 1; l >= 0; l--) {
        dif[l] = x[l];
        for (int r = l + 1; r < n; r++)
            // dif[r] ainda é o de x[l+1..r]; dif[r-1] já é o de x[l..r-1].
            dif[r] = max(x[l] - dif[r], x[r] - dif[r - 1]);
    }
    cout << (total + dif[n - 1]) / 2 << '\n';
}
