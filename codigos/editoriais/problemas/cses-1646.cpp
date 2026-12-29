#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // soma[i] = x_1 + x_2 + ... + x_i, com soma[0] = 0
    vector<long long> soma(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        soma[i] = soma[i - 1] + x;
    }
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << soma[b] - soma[a - 1] << '\n';
    }
}
