#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) cin >> l[i] >> r[i];

    // Cada vetor é ordenado sozinho: só importa contar, e não saber de
    // qual sala veio cada valor.
    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    while (q--) {
        int s, e;
        cin >> s >> e;
        // Reservas que terminam antes do pedido ou no instante s: R <= s
        auto antes = upper_bound(r.begin(), r.end(), s) - r.begin();
        // Reservas que começam depois do pedido ou no instante e: L >= e
        auto depois = l.end() - lower_bound(l.begin(), l.end(), e);
        cout << antes + depois << '\n';
    }
}
