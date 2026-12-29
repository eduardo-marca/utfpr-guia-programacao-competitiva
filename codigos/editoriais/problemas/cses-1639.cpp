#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();

    // dist[i][j]: operações para transformar as i primeiras letras de a
    // nas j primeiras letras de b
    vector<vector<int>> dist(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) {
            if (i == 0) dist[i][j] = j;       // acrescenta tudo
            else if (j == 0) dist[i][j] = i;  // remove tudo
            else {
                int troca = dist[i - 1][j - 1] + (a[i - 1] != b[j - 1]);
                int remove = dist[i - 1][j] + 1;
                int acrescenta = dist[i][j - 1] + 1;
                dist[i][j] = min({troca, remove, acrescenta});
            }
        }
    cout << dist[n][m] << '\n';
}
