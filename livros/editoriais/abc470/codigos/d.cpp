#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // inv é sempre a inversa de p: inv[p[i]] = i.
    vector<int> p(n + 1), inv(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        inv[p[i]] = i;
    }

    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int x, y;
            cin >> x >> y;
            swap(p[x], p[y]);
            // Os dois valores mudaram de posição: corrige a inversa.
            inv[p[x]] = x;
            inv[p[y]] = y;
        } else {
            swap(p, inv);  // O(1): troca só os ponteiros dos vetores
        }
    }
    for (int i = 1; i <= n; i++) cout << p[i] << " \n"[i == n];
}
