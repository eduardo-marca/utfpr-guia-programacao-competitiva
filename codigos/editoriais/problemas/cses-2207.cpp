#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Acima deste tamanho, o primeiro sempre ganha (conferido até 10^6).
    const int LIMITE = 3000;
    vector<int> g(LIMITE + 1, 0);  // número de Grundy de cada monte
    vector<int> visto(LIMITE + 1, 0);
    for (int n = 3; n <= LIMITE; n++) {
        for (int a = 1; 2 * a < n; a++) visto[g[a] ^ g[n - a]] = n;
        while (visto[g[n]] == n) g[n]++;  // menor valor que não aparece
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        bool primeiro = n > LIMITE || g[n] != 0;
        cout << (primeiro ? "first" : "second") << '\n';
    }
}
