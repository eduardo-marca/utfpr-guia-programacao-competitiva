#include <bits/stdc++.h>
using namespace std;

int folhas = 1;
vector<int> maior;  // maior[v]: maior valor do trecho do nó v

void troca(int p, int valor) {
    p += folhas;
    maior[p] = valor;
    for (p /= 2; p > 0; p /= 2) maior[p] = max(maior[2 * p], maior[2 * p + 1]);
}

// Maior valor em [l, r).
int consulta(int l, int r) {
    int resposta = -1;
    for (l += folhas, r += folhas; l < r; l /= 2, r /= 2) {
        if (l % 2 == 1) resposta = max(resposta, maior[l++]);
        if (r % 2 == 1) resposta = max(resposta, maior[--r]);
    }
    return resposta;
}

// Primeira posição >= x com valor >= v, ou -1. O nó cobre [l, r).
int primeira(int no, int l, int r, int x, int v) {
    if (r <= x || maior[no] < v) return -1;  // nada aqui serve
    if (r - l == 1) return l;
    int m = (l + r) / 2;
    int p = primeira(2 * no, l, m, x, v);
    if (p != -1) return p;
    return primeira(2 * no + 1, m, r, x, v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    while (folhas < n) folhas *= 2;
    maior.assign(2 * folhas, -1);
    for (int i = 0; i < n; i++) cin >> maior[folhas + i];
    for (int v = folhas - 1; v > 0; v--)
        maior[v] = max(maior[2 * v], maior[2 * v + 1]);

    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) {
            troca(a - 1, b);
        } else if (tipo == 2) {
            cout << consulta(a - 1, b) << '\n';
        } else {
            int p = primeira(1, 0, folhas, a - 1, b);
            cout << (p == -1 ? n + 1 : p + 1) << '\n';
        }
    }
}
