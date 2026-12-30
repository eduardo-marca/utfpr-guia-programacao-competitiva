#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        string p, q;
        cin >> n >> m >> p >> q;

        // saldo[c] = vezes que c aparece em p menos vezes que aparece em q.
        // Cancelar um par (um de cada lado) não muda o saldo.
        array<int, 26> saldo{}, alvo{};
        for (char c : p) saldo[c - 'a']++;
        for (char c : q) saldo[c - 'a']--;
        for (char c : string("six")) alvo[c - 'a']++;

        cout << (saldo == alvo ? "YES" : "NO") << '\n';
    }
}
