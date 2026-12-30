#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// SBC 2026 A (Alta Frequência): sinal da soma de c - v nos primeiros n
// níveis. Soma de prefixos. O(N + Q).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vi s(n + 1, 0);                      // s[i]: soma dos i primeiros
    for (int i = 1; i <= n; i++) {
        int c, v;
        cin >> c >> v;
        s[i] = s[i - 1] + c - v;
    }
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        cout << (s[k] > 0 ? "COMPRA" : s[k] < 0 ? "VENDA" : "NEUTRO") << '\n';
    }
}
