#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, q;
    cin >> l >> q;
    set<int> cortes = {0, l};  // as pontas contam como cortes
    while (q--) {
        int c, x;
        cin >> c >> x;
        if (c == 1) {
            cortes.insert(x);
        } else {
            auto direita = cortes.lower_bound(x);  // primeiro corte >= x
            auto esquerda = prev(direita);         // o corte anterior
            cout << *direita - *esquerda << '\n';
        }
    }
}
