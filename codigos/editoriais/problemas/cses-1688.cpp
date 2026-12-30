#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    const int NIVEIS = 18;  // 2^18 > 2 * 10^5
    // sobe[j][v]: chefe 2^j níveis acima de v (o diretor fica em 1)
    vector<vector<int>> sobe(NIVEIS, vector<int>(n + 1, 1));
    vector<int> nivel(n + 1, 0);
    for (int v = 2; v <= n; v++) {
        cin >> sobe[0][v];
        nivel[v] = nivel[sobe[0][v]] + 1;  // o chefe tem número menor
    }
    for (int j = 1; j < NIVEIS; j++)
        for (int v = 1; v <= n; v++)
            sobe[j][v] = sobe[j - 1][sobe[j - 1][v]];

    while (q--) {
        int a, b;
        cin >> a >> b;
        if (nivel[a] < nivel[b]) swap(a, b);
        // Leva a ao nível de b.
        int k = nivel[a] - nivel[b];
        for (int j = 0; j < NIVEIS; j++)
            if (k >> j & 1) a = sobe[j][a];
        if (a != b) {
            // Sobe os dois enquanto continuam diferentes.
            for (int j = NIVEIS - 1; j >= 0; j--)
                if (sobe[j][a] != sobe[j][b]) {
                    a = sobe[j][a];
                    b = sobe[j][b];
                }
            a = sobe[0][a];
        }
        cout << a << '\n';
    }
}
