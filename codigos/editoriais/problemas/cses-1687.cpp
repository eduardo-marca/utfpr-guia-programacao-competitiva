#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    const int NIVEIS = 18;  // 2^18 > 2 * 10^5
    // sobe[j][v]: chefe 2^j níveis acima de v; 0 = não existe
    vector<vector<int>> sobe(NIVEIS, vector<int>(n + 1, 0));
    for (int v = 2; v <= n; v++) cin >> sobe[0][v];
    for (int j = 1; j < NIVEIS; j++)
        for (int v = 1; v <= n; v++)
            sobe[j][v] = sobe[j - 1][sobe[j - 1][v]];

    while (q--) {
        int x, k;
        cin >> x >> k;
        for (int j = 0; j < NIVEIS; j++)
            if (k >> j & 1) x = sobe[j][x];
        cout << (x == 0 ? -1 : x) << '\n';
    }
}
