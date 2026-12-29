#include <bits/stdc++.h>
using namespace std;

// resto[no][k]: quantos números do trecho têm resto k na divisão por 3
vector<array<int, 3>> resto;
vector<int> pendente;  // soma ainda não passada aos filhos (0, 1 ou 2)

void aplicar(int no, int v) {  // soma v a todo o trecho do nó
    auto [r0, r1, r2] = resto[no];
    if (v == 1) resto[no] = {r2, r0, r1};
    if (v == 2) resto[no] = {r1, r2, r0};
    pendente[no] = (pendente[no] + v) % 3;
}

void descer(int no) {
    aplicar(2 * no, pendente[no]);
    aplicar(2 * no + 1, pendente[no]);
    pendente[no] = 0;
}

void construir(int no, int l, int r) {
    resto[no] = {r - l + 1, 0, 0};  // tudo começa em zero
    if (l == r) return;
    int m = (l + r) / 2;
    construir(2 * no, l, m);
    construir(2 * no + 1, m + 1, r);
}

void somar(int no, int l, int r, int a, int b) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        aplicar(no, 1);
        return;
    }
    descer(no);
    int m = (l + r) / 2;
    somar(2 * no, l, m, a, b);
    somar(2 * no + 1, m + 1, r, a, b);
    for (int k = 0; k < 3; k++)
        resto[no][k] = resto[2 * no][k] + resto[2 * no + 1][k];
}

int contar(int no, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return resto[no][0];
    descer(no);
    int m = (l + r) / 2;
    return contar(2 * no, l, m, a, b) + contar(2 * no + 1, m + 1, r, a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    resto.resize(4 * n);
    pendente.assign(4 * n, 0);
    construir(1, 0, n - 1);
    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 0) somar(1, 0, n - 1, a, b);
        else cout << contar(1, 0, n - 1, a, b) << '\n';
    }
}
