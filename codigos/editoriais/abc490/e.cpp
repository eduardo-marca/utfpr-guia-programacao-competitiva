#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    // Compras abertas, da mais antiga para a mais nova, agrupadas pela
    // pilha em que começaram: (pilha inicial, quantidade).
    deque<pair<int, long long>> abertas;
    long long total_abertas = 0, compras = 0;

    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;

        // 1) Compras que já cobriram k pilhas terminam.
        if (!abertas.empty() && abertas.front().first == i - k) {
            total_abertas -= abertas.front().second;
            abertas.pop_front();
        }

        // 2) Sobram compras: fecha as mais antigas.
        while (total_abertas > a) {
            long long fecha = min(total_abertas - a, abertas.front().second);
            total_abertas -= fecha;
            abertas.front().second -= fecha;
            if (abertas.front().second == 0) abertas.pop_front();
        }

        // 3) Faltam compras: abre novas aqui.
        if (total_abertas < a) {
            compras += a - total_abertas;
            abertas.push_back({i, a - total_abertas});
            total_abertas = a;
        }
    }
    cout << compras << '\n';
}
