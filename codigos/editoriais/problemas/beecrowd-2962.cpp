#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> pai;
    DSU(int n) : pai(n) { iota(pai.begin(), pai.end(), 0); }
    int acha(int x) {
        while (pai[x] != x) x = pai[x] = pai[pai[x]];
        return x;
    }
    void une(int a, int b) { pai[acha(a)] = acha(b); }
};

int main() {
    int m, n, k;
    cin >> m >> n >> k;
    vector<long long> x(k), y(k), s(k);
    // Dois nós a mais: as paredes que levam à entrada e as do quadro
    const int A = k, B = k + 1;
    DSU dsu(k + 2);
    for (int i = 0; i < k; i++) {
        cin >> x[i] >> y[i] >> s[i];
        if (x[i] - s[i] <= 0 || y[i] + s[i] >= n) dsu.une(i, A);
        if (y[i] - s[i] <= 0 || x[i] + s[i] >= m) dsu.une(i, B);
        for (int j = 0; j < i; j++) {
            long long dx = x[i] - x[j], dy = y[i] - y[j], r = s[i] + s[j];
            if (dx * dx + dy * dy <= r * r) dsu.une(i, j);
        }
    }
    // Uma barreira ligando os dois lados separa a entrada do quadro
    cout << (dsu.acha(A) == dsu.acha(B) ? 'N' : 'S') << '\n';
}
