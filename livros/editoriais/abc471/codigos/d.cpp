#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    long long v;
    cin >> q >> v;
    // Guarda t - w de cada bateria: o instante em que ela estaria com carga
    // 0. A menor chave é a bateria mais carregada.
    priority_queue<long long, vector<long long>, greater<>> fila;
    while (q--) {
        int tipo;
        long long t;
        cin >> tipo >> t;
        if (tipo == 1) {
            long long w;
            cin >> w;
            fila.push(t - w);
        } else if (fila.empty()) {
            cout << -1 << '\n';
        } else {
            cout << min(v, t - fila.top()) << '\n';
            fila.pop();
        }
    }
}
