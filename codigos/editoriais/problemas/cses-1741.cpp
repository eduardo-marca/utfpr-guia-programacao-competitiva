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

    const int M = 1'000'000;  // desloca as coordenadas para 0..2M
    int n;
    cin >> n;
    vector<array<int, 4>> eventos;  // {x, y1, y2, +1 ou -1}
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        eventos.push_back({x1, y1 + M, y2 + M, 1});
        eventos.push_back({x2, y1 + M, y2 + M, -1});
    }
    sort(eventos.begin(), eventos.end());

    Uniao u(2 * M);
    long long area = 0;
    int antes = eventos[0][0];
    for (auto [x, y1, y2, v] : eventos) {
        area += (long long)(x - antes) * u.coberto[1];
        u.soma(y1, y2, v);
        antes = x;
    }
    cout << area << '\n';
}
