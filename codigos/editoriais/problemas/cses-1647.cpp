#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // menor[j][i]: mínimo dos 2^j elementos que começam na posição i
    vector<vector<int>> menor(1, vector<int>(n));
    for (int& v : menor[0]) cin >> v;
    for (int j = 1; (1 << j) <= n; j++) {
        int metade = 1 << (j - 1);
        menor.push_back(vector<int>(n - (1 << j) + 1));
        for (int i = 0; i + (1 << j) <= n; i++)
            menor[j][i] = min(menor[j - 1][i], menor[j - 1][i + metade]);
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        a--;  // agora o intervalo é [a, b), a partir de 0
        int j = 31 - __builtin_clz(b - a);  // maior 2^j que cabe
        cout << min(menor[j][a], menor[j][b - (1 << j)]) << '\n';
    }
}
