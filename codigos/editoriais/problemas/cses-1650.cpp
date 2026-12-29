#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> prefixo(n + 1, 0);  // prefixo[i]: xor dos i primeiros
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        prefixo[i] = prefixo[i - 1] ^ x;
    }
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << (prefixo[b] ^ prefixo[a - 1]) << '\n';
    }
}
