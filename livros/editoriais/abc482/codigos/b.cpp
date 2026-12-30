#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> s(5);
    for (string& linha : s) cin >> linha;

    // Marcas que faltam em cada uma das 12 retas: 5 linhas, 5 colunas e
    // 2 diagonais.
    vector<int> linha(5), coluna(5), diagonal(2);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) {
            if (s[i][j] == 'o') continue;
            linha[i]++;
            coluna[j]++;
            if (i == j) diagonal[0]++;
            if (i + j == 4) diagonal[1]++;
        }

    int resp = 5;
    for (const auto& retas : {linha, coluna, diagonal})
        for (int falta : retas) resp = min(resp, falta);
    cout << resp << '\n';
}
