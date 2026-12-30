#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// SBC 2024 L (Lexicograficamente Máximo): os bits 1 de cada posição vão
// para os primeiros números. O(30 n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi qtd(30, 0), r(n, 0);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        for (int b = 0; b < 30; b++) qtd[b] += a >> b & 1;
    }
    for (int b = 0; b < 30; b++)
        for (int i = 0; i < qtd[b]; i++) r[i] |= 1 << b;
    for (int i = 0; i < n; i++) cout << r[i] << " \n"[i == n - 1];
}
