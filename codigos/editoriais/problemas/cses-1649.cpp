#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // As folhas são arv[n] a arv[2n - 1]; o pai de i é i / 2.
    vector<int> arv(2 * n);
    for (int i = 0; i < n; i++) cin >> arv[n + i];
    for (int i = n - 1; i > 0; i--) arv[i] = min(arv[2 * i], arv[2 * i + 1]);

    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) {
            int i = a - 1 + n;
            arv[i] = b;
            for (i /= 2; i > 0; i /= 2)
                arv[i] = min(arv[2 * i], arv[2 * i + 1]);
        } else {
            int menor = INT_MAX;
            // Intervalo [l, r) de nós; sobe um nível a cada passo.
            for (int l = a - 1 + n, r = b + n; l < r; l /= 2, r /= 2) {
                if (l % 2 == 1) menor = min(menor, arv[l++]);
                if (r % 2 == 1) menor = min(menor, arv[--r]);
            }
            cout << menor << '\n';
        }
    }
}
