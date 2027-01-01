#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    map<int, vector<int>> posicoes;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        posicoes[a].push_back(i);  // entram já em ordem crescente
    }
    while (q--) {
        int x, k;
        cin >> x >> k;
        auto it = posicoes.find(x);
        if (it == posicoes.end() || k > (int)it->second.size()) {
            cout << -1 << '\n';
        } else {
            cout << it->second[k - 1] << '\n';
        }
    }
}
