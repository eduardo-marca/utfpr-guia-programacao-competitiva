#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int folhas = 1;
    while (folhas < n) folhas *= 2;
    // maior[v]: mais quartos livres em um hotel do trecho do nó v.
    // As folhas vão de folhas a 2 * folhas - 1; as que sobram valem 0.
    vector<int> maior(2 * folhas, 0);
    for (int i = 0; i < n; i++) cin >> maior[folhas + i];
    for (int v = folhas - 1; v > 0; v--)
        maior[v] = max(maior[2 * v], maior[2 * v + 1]);

    while (m--) {
        int r;
        cin >> r;
        if (maior[1] < r) {  // nenhum hotel serve
            cout << 0 << ' ';
            continue;
        }
        int v = 1;
        while (v < folhas) {
            v *= 2;                 // tenta o filho da esquerda
            if (maior[v] < r) v++;  // não serve: vai para o da direita
        }
        cout << v - folhas + 1 << ' ';
        maior[v] -= r;
        for (v /= 2; v > 0; v /= 2)
            maior[v] = max(maior[2 * v], maior[2 * v + 1]);
    }
    cout << '\n';
}
