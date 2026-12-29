#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, l;
    cin >> n >> m >> l;
    vector<bool> acesa(m + 1, false);
    int acesas = l;  // quantas estão acesas agora
    while (l--) {
        int x;
        cin >> x;
        acesa[x] = true;
    }
    vector<vector<int>> interruptor(n);
    for (auto& lampadas : interruptor) {
        int k;
        cin >> k;
        lampadas.resize(k);
        for (int& y : lampadas) cin >> y;
    }

    // Depois de duas voltas completas, o painel volta ao começo.
    for (int vez = 0; vez < 2 * n; vez++) {
        for (int y : interruptor[vez % n]) {
            acesas += acesa[y] ? -1 : 1;
            acesa[y] = !acesa[y];
        }
        if (acesas == 0) {
            cout << vez + 1 << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}
