#include <bits/stdc++.h>
using namespace std;

const int MAX = 100005;
typedef array<int, 9> Contagem;  // cont[x] = quantas teclas têm a nota x
Contagem cont[4 * MAX];
int falta[4 * MAX];  // quanto ainda somar às notas dos filhos

// Soma f a todas as notas do nó: quem era x vira (x + f) % 9.
void aplica(int no, int f) {
    Contagem nova;
    for (int x = 0; x < 9; x++) nova[(x + f) % 9] = cont[no][x];
    cont[no] = nova;
    falta[no] = (falta[no] + f) % 9;
}

void repassa(int no) {
    if (falta[no] == 0) return;
    aplica(2 * no, falta[no]);
    aplica(2 * no + 1, falta[no]);
    falta[no] = 0;
}

void junta(int no) {
    for (int x = 0; x < 9; x++)
        cont[no][x] = cont[2 * no][x] + cont[2 * no + 1][x];
}

void monta(int no, int l, int r) {
    if (l == r) {
        cont[no][1] = 1;  // toda tecla começa com a nota 1
        return;
    }
    int m = (l + r) / 2;
    monta(2 * no, l, m);
    monta(2 * no + 1, m + 1, r);
    junta(no);
}

// Acumula em soma as contagens do intervalo [a, b].
void consulta(int no, int l, int r, int a, int b, Contagem& soma) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        for (int x = 0; x < 9; x++) soma[x] += cont[no][x];
        return;
    }
    repassa(no);
    int m = (l + r) / 2;
    consulta(2 * no, l, m, a, b, soma);
    consulta(2 * no + 1, m + 1, r, a, b, soma);
}

void atualiza(int no, int l, int r, int a, int b, int f) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        aplica(no, f);
        return;
    }
    repassa(no);
    int m = (l + r) / 2;
    atualiza(2 * no, l, m, a, b, f);
    atualiza(2 * no + 1, m + 1, r, a, b, f);
    junta(no);
}

void imprime(int no, int l, int r) {
    if (l == r) {
        for (int x = 0; x < 9; x++)
            if (cont[no][x]) cout << x << '\n';
        return;
    }
    repassa(no);
    int m = (l + r) / 2;
    imprime(2 * no, l, m);
    imprime(2 * no + 1, m + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    monta(1, 0, n - 1);
    while (q--) {
        int a, b;
        cin >> a >> b;
        Contagem soma{};
        consulta(1, 0, n - 1, a, b, soma);
        int f = 0;
        for (int x = 0; x < 9; x++)
            if (soma[x] >= soma[f]) f = x;  // ">=": no empate, a maior nota
        atualiza(1, 0, n - 1, a, b, f);
    }
    imprime(1, 0, n - 1);
}
