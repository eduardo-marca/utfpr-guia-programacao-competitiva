#include <bits/stdc++.h>
using namespace std;

// Área da união de retângulos, com varredura em x. Cada nó da árvore
// guarda quantos retângulos o cobrem inteiro e o comprimento coberto.
struct Uniao {
    int n;
    vector<int> vezes, coberto;
    Uniao(int n) : n(n), vezes(4 * n, 0), coberto(4 * n, 0) {}

    // Soma v em [a, b); o nó no representa [l, r)
    void soma(int a, int b, int v, int no, int l, int r) {
        if (b <= l || r <= a) return;
        int m = (l + r) / 2;
        if (a <= l && r <= b) {
            vezes[no] += v;
        } else {
            soma(a, b, v, 2 * no, l, m);
            soma(a, b, v, 2 * no + 1, m, r);
        }
        if (vezes[no] > 0) coberto[no] = r - l;
        else if (r - l == 1) coberto[no] = 0;
        else coberto[no] = coberto[2 * no] + coberto[2 * no + 1];
    }
    void soma(int a, int b, int v) { soma(a, b, v, 1, 0, n); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 4>> rio(n);  // {x1, y1, x2, y2}
    for (auto& [x1, y1, x2, y2] : rio) {
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
    }
    long long p;
    int a1, b1, a2, b2;  // o território
    cin >> p >> a1 >> b1 >> a2 >> b2;
    long long total = (long long)(a2 - a1) * (b2 - b1);

    // Área preservada com distância r, só dentro do território
    auto area = [&](int r) {
        vector<array<int, 4>> eventos;
        for (auto [x1, y1, x2, y2] : rio) {
            int xa = max(x1 - r, a1), xb = min(x2 + r, a2);
            int ya = max(y1 - r, b1), yb = min(y2 + r, b2);
            eventos.push_back({xa, ya - b1, yb - b1, 1});
            eventos.push_back({xb, ya - b1, yb - b1, -1});
        }
        sort(eventos.begin(), eventos.end());
        Uniao u(b2 - b1);
        long long soma = 0;
        int antes = a1;
        for (auto [x, ya, yb, v] : eventos) {
            soma += (long long)(x - antes) * u.coberto[1];
            u.soma(ya, yb, v);
            antes = x;
        }
        return soma;
    };

    int lo = 0, hi = 100'000;  // com lo não basta; com hi basta
    while (hi - lo > 1) {
        int meio = (lo + hi) / 2;
        if (area(meio) * 100 >= p * total) hi = meio;
        else lo = meio;
    }
    cout << hi << '\n';
}
