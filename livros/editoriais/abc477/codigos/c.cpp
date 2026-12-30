#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    string s, t;
    cin >> q >> s >> t;
    const int n = s.size(), m = t.size();

    // prox[i]: menor posição p >= i em que t aparece em s (índices a
    // partir de 0), ou INF se não houver nenhuma.
    const int INF = 1e9;
    vector<int> prox(n + 1, INF);
    for (int i = n - 1; i >= 0; i--)
        prox[i] = s.compare(i, m, t) == 0 ? i : prox[i + 1];

    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;
        // A primeira ocorrência a partir de l é a que termina mais cedo.
        cout << (prox[l] + m - 1 <= r ? "Yes" : "No") << '\n';
    }
}
