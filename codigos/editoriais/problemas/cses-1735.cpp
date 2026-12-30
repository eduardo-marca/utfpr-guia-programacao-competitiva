#include <bits/stdc++.h>
using namespace std;

struct No {
    long long soma = 0;
    long long troca = 0;  // 0 = nenhuma troca pendente (os valores são >= 1)
    long long mais = 0;   // aumento pendente, aplicado depois da troca
};

int n, q;
vector<No> arv;

// Aplica no nó inteiro, que tem tam elementos: troca e depois aumento.
void aplica(int v, int tam, long long troca, long long mais) {
    if (troca != 0) {
        arv[v].soma = troca * tam;
        arv[v].troca = troca;
        arv[v].mais = 0;  // a troca apaga os aumentos anteriores
    }
    arv[v].soma += mais * tam;
    arv[v].mais += mais;
}

// Passa o que está pendente para os filhos.
void desce(int v, int l, int r) {
    int m = (l + r) / 2;
    aplica(2 * v, m - l + 1, arv[v].troca, arv[v].mais);
    aplica(2 * v + 1, r - m, arv[v].troca, arv[v].mais);
    arv[v].troca = arv[v].mais = 0;
}

void muda(int v, int l, int r, int a, int b, long long troca, long long mais) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        aplica(v, r - l + 1, troca, mais);
        return;
    }
    desce(v, l, r);
    int m = (l + r) / 2;
    muda(2 * v, l, m, a, b, troca, mais);
    muda(2 * v + 1, m + 1, r, a, b, troca, mais);
    arv[v].soma = arv[2 * v].soma + arv[2 * v + 1].soma;
}

long long consulta(int v, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return arv[v].soma;
    desce(v, l, r);
    int m = (l + r) / 2;
    return consulta(2 * v, l, m, a, b) + consulta(2 * v + 1, m + 1, r, a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    arv.resize(4 * n);
    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;
        muda(1, 1, n, i, i, t, 0);
    }
    while (q--) {
        int tipo, a, b, x;
        cin >> tipo >> a >> b;
        if (tipo == 3) {
            cout << consulta(1, 1, n, a, b) << '\n';
            continue;
        }
        cin >> x;
        if (tipo == 1) muda(1, 1, n, a, b, 0, x);
        else muda(1, 1, n, a, b, x, 0);
    }
}
