#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> pedidos(m);  // (b, a): ordena pelo fim
    for (auto& [b, a] : pedidos) cin >> a >> b;
    sort(pedidos.begin(), pedidos.end());

    int ultima = 0;  // última ponte removida (a ponte i liga i e i + 1)
    int removidas = 0;
    for (auto& [b, a] : pedidos) {
        if (ultima < a) {  // nenhuma removida entre a e b
            ultima = b - 1;
            removidas++;
        }
    }
    cout << removidas << '\n';
}
