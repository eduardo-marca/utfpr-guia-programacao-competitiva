#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> c(n);
    for (int& x : c) cin >> x;

    const int INF = 1e9;  // não há cor diferente daquele lado
    vector<int> esq(n, INF), dir(n, INF);

    // esq[i]: distância até a cor diferente mais próxima à esquerda.
    for (int i = 1; i < n; i++) {
        if (c[i] != c[i - 1]) esq[i] = 1;
        else if (esq[i - 1] != INF) esq[i] = esq[i - 1] + 1;
    }
    // dir[i]: a mesma coisa, à direita.
    for (int i = n - 2; i >= 0; i--) {
        if (c[i] != c[i + 1]) dir[i] = 1;
        else if (dir[i + 1] != INF) dir[i] = dir[i + 1] + 1;
    }

    for (int i = 0; i < n; i++)
        cout << min(esq[i], dir[i]) << (i + 1 < n ? ' ' : '\n');
}
