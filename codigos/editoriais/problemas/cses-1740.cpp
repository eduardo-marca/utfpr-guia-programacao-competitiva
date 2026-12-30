#include <bits/stdc++.h>
using namespace std;

const int DESLOCA = 1'000'001;        // leva -10^6 à posição 1
const int TAM = 2 * 1'000'000 + 1;    // quantidade de alturas

int bit[TAM + 1];  // árvore de Fenwick: horizontais ativas em cada altura

void soma(int y, int v) {
    for (int i = y + DESLOCA; i <= TAM; i += i & -i) bit[i] += v;
}

int ate(int y) {  // quantas horizontais ativas têm altura até y
    int s = 0;
    for (int i = y + DESLOCA; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Evento: (x, tipo, y1, y2). Tipos: 0 = começa uma horizontal,
    // 1 = vertical, 2 = termina uma horizontal.
    vector<array<int, 4>> eventos;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (y1 == y2) {
            eventos.push_back({x1, 0, y1, y1});
            eventos.push_back({x2, 2, y1, y1});
        } else {
            eventos.push_back({x1, 1, y1, y2});
        }
    }
    sort(eventos.begin(), eventos.end());

    long long cruzamentos = 0;
    for (auto [x, tipo, y1, y2] : eventos) {
        if (tipo == 0) soma(y1, 1);
        else if (tipo == 2) soma(y1, -1);
        else cruzamentos += ate(y2) - ate(y1);
    }
    cout << cruzamentos << '\n';
}
