#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> s(n);
    for (string& t : s) cin >> t;

    // g[t]: soma, sobre os conjuntos de t posições apagadas, dos pares de
    // strings que ficam iguais.
    long long g[3] = {0, 0, 0};
    vector<int> cod(n);
    for (int apaga = 0; apaga < 1 << m; apaga++) {
        int t = __builtin_popcount(apaga);
        if (t > 2) continue;
        for (int i = 0; i < n; i++) {
            cod[i] = 0;  // número em base 26, menor que 26^6 < 2^31
            for (int j = 0; j < m; j++)
                if (!(apaga >> j & 1)) cod[i] = cod[i] * 26 + (s[i][j] - 'a');
        }
        sort(cod.begin(), cod.end());
        long long iguais = 0;  // quantos códigos anteriores são iguais a este
        for (int i = 1; i < n; i++) {
            iguais = cod[i] == cod[i - 1] ? iguais + 1 : 0;
            g[t] += iguais;
        }
    }

    // e[d]: pares com distância exatamente d. Um par de distância d aparece
    // em g[t] uma vez para cada conjunto que contém as d diferenças.
    long long e0 = g[0];
    long long e1 = g[1] - m * e0;
    long long e2 = g[2] - m * (m - 1) / 2 * e0 - (m - 1) * e1;
    cout << e0 + e1 + e2 << '\n';
}
