// CSES 1676 (Road Construction): após cada estrada nova, o número de
// componentes e o tamanho da maior. O(n + m) na prática. Cidades 1..n.
// Cole aqui o DSU da apostila (dsu.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/dsu.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    DSU d(n);
    int maior = 1;                  // nunca diminui
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (d.unir(a - 1, b - 1)) maior = max(maior, d.tamanho(a - 1));
        cout << d.componentes << ' ' << maior << '\n';
    }
}
