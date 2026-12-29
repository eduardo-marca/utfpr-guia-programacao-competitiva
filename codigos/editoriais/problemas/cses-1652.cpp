#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // s[i][j]: árvores nas i primeiras linhas e j primeiras colunas
    vector<vector<int>> s(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) {
        string linha;
        cin >> linha;
        for (int j = 1; j <= n; j++) {
            int arvore = linha[j - 1] == '*';
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + arvore;
        }
    }
    while (q--) {
        int y1, x1, y2, x2;
        cin >> y1 >> x1 >> y2 >> x2;
        cout << s[y2][x2] - s[y1 - 1][x2] - s[y2][x1 - 1] + s[y1 - 1][x1 - 1]
             << '\n';
    }
}
