#include <bits/stdc++.h>
using namespace std;

const int MAX = 200005;
long long soma[4 * MAX];
// Progressão ainda não repassada aos filhos: inicio, inicio + razao, ...
long long inicio[4 * MAX], razao[4 * MAX];
int t[MAX];

// Soma ini, ini + r, ini + 2r, ... às tam posições do nó.
void aplica(int no, long long tam, long long ini, long long r) {
    soma[no] += ini * tam + r * (tam * (tam - 1) / 2);
    inicio[no] += ini;
    razao[no] += r;
}

void repassa(int no, int l, int r) {
    int m = (l + r) / 2;
    aplica(2 * no, m - l + 1, inicio[no], razao[no]);
    // O filho direito começa m - l + 1 termos depois.
    aplica(2 * no + 1, r - m, inicio[no] + razao[no] * (m - l + 1), razao[no]);
    inicio[no] = razao[no] = 0;
}

void monta(int no, int l, int r) {
    if (l == r) {
        soma[no] = t[l];
        return;
    }
    int m = (l + r) / 2;
    monta(2 * no, l, m);
    monta(2 * no + 1, m + 1, r);
    soma[no] = soma[2 * no] + soma[2 * no + 1];
}

void atualiza(int no, int l, int r, int a, int b) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        aplica(no, r - l + 1, l - a + 1, 1);  // a posição l recebe l - a + 1
        return;
    }
    repassa(no, l, r);
    int m = (l + r) / 2;
    atualiza(2 * no, l, m, a, b);
    atualiza(2 * no + 1, m + 1, r, a, b);
    soma[no] = soma[2 * no] + soma[2 * no + 1];
}

long long consulta(int no, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return soma[no];
    repassa(no, l, r);
    int m = (l + r) / 2;
    return consulta(2 * no, l, m, a, b) + consulta(2 * no + 1, m + 1, r, a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> t[i];
    monta(1, 1, n);
    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) atualiza(1, 1, n, a, b);
        else cout << consulta(1, 1, n, a, b) << '\n';
    }
}
