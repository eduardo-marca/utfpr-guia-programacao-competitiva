#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        if (n % 2 == 0 || k % 2 == 1 || k < n - 1 || k > (n * n - 1) / 2) {
            cout << "No\n";
            continue;
        }
        string s;
        auto anda = [&](char c, int vezes) { s.append(vezes, c); };

        int linhas = n, colunas = n;  // retângulo que falta percorrer
        // Percorre as duas linhas de cima: vai pela primeira, volta pela
        // segunda e desce.
        auto duas_linhas = [&]() {
            anda('R', colunas - 1);
            anda('D', 1);
            anda('L', colunas - 1);
            anda('D', 1);
            linhas -= 2;
        };

        int extra = k - (n - 1);  // passos R além do mínimo
        for (; extra >= n - 1; extra -= n - 1) duas_linhas();
        if (extra > 0) {
            // Pares de colunas inteiras, até restarem extra + 1 colunas.
            for (; colunas > extra + 1; colunas -= 2) {
                anda('D', linhas - 1);
                anda('R', 1);
                anda('U', linhas - 1);
                anda('R', 1);
            }
            duas_linhas();
        }
        // O resto vai por colunas: descendo, subindo, ..., descendo.
        for (int c = 0; c < colunas; c++) {
            if (c > 0) anda('R', 1);
            anda(c % 2 == 0 ? 'D' : 'U', linhas - 1);
        }
        cout << "Yes\n" << s << '\n';
    }
}
