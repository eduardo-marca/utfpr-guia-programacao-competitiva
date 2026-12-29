#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<long long> bit;  // árvore de Fenwick, posições de 1 a n

// Soma v na posição i.
void soma(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

// Soma das posições 1 a i.
long long prefixo(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    bit.assign(n + 1, 0);
    vector<long long> x(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        soma(i, x[i]);
    }
    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) {
            soma(a, b - x[a]);  // só a diferença entre o novo e o antigo
            x[a] = b;
        } else {
            cout << prefixo(b) - prefixo(a - 1) << '\n';
        }
    }
}
