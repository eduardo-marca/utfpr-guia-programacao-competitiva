#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> ligados(m), p(m);  // ligados[i]: interruptores da lâmpada i
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        while (k--) {
            int s;
            cin >> s;
            ligados[i] |= 1 << (s - 1);
        }
    }
    for (int& x : p) cin >> x;

    int maneiras = 0;
    for (int estado = 0; estado < (1 << n); estado++) {
        bool todas = true;
        for (int i = 0; i < m; i++) {
            int acesos = __builtin_popcount(estado & ligados[i]);
            if (acesos % 2 != p[i]) todas = false;
        }
        if (todas) maneiras++;
    }
    cout << maneiras << '\n';
}
