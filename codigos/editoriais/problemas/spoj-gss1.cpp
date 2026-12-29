#include <bits/stdc++.h>
using namespace std;

struct Trecho { int soma, prefixo, sufixo, melhor; };

Trecho juntar(const Trecho& a, const Trecho& b) {  // a à esquerda de b
    return {a.soma + b.soma,
            max(a.prefixo, a.soma + b.prefixo),
            max(b.sufixo, b.soma + a.sufixo),
            max({a.melhor, b.melhor, a.sufixo + b.prefixo})};
}

vector<Trecho> t;

void construir(int no, int l, int r, const vector<int>& a) {
    if (l == r) {
        t[no] = {a[l], a[l], a[l], a[l]};
        return;
    }
    int m = (l + r) / 2;
    construir(2 * no, l, m, a);
    construir(2 * no + 1, m + 1, r, a);
    t[no] = juntar(t[2 * no], t[2 * no + 1]);
}

Trecho consultar(int no, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[no];
    int m = (l + r) / 2;
    if (y <= m) return consultar(2 * no, l, m, x, y);
    if (x > m) return consultar(2 * no + 1, m + 1, r, x, y);
    return juntar(consultar(2 * no, l, m, x, y),
                  consultar(2 * no + 1, m + 1, r, x, y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    t.resize(4 * n);
    construir(1, 0, n - 1, a);

    cin >> m;
    while (m--) {
        int x, y;
        cin >> x >> y;
        cout << consultar(1, 0, n - 1, x - 1, y - 1).melhor << '\n';
    }
}
