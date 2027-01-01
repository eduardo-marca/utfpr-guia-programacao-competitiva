#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

struct No {
    long long soma = 0;
    long long b = 1, c = 0;  // falta aplicar x -> b * x + c nos filhos
};

vector<No> arv;
vector<long long> a;

// Aplica x -> b * x + c nos tam elementos do nó v.
void aplica(int v, int tam, long long b, long long c) {
    No& no = arv[v];
    no.soma = (b * no.soma + c * tam) % MOD;
    no.b = b * no.b % MOD;  // primeiro a antiga, depois a nova
    no.c = (b * no.c + c) % MOD;
}

void desce(int v, int l, int m, int r) {
    No& no = arv[v];
    if (no.b == 1 && no.c == 0) return;
    aplica(2 * v, m - l, no.b, no.c);
    aplica(2 * v + 1, r - m, no.b, no.c);
    no.b = 1;
    no.c = 0;
}

void constroi(int v, int l, int r) {  // trecho [l, r)
    if (r - l == 1) {
        arv[v].soma = a[l];
        return;
    }
    int m = (l + r) / 2;
    constroi(2 * v, l, m);
    constroi(2 * v + 1, m, r);
    arv[v].soma = (arv[2 * v].soma + arv[2 * v + 1].soma) % MOD;
}

void muda(int v, int l, int r, int x, int y, long long b, long long c) {
    if (y <= l || r <= x) return;
    if (x <= l && r <= y) {
        aplica(v, r - l, b, c);
        return;
    }
    int m = (l + r) / 2;
    desce(v, l, m, r);
    muda(2 * v, l, m, x, y, b, c);
    muda(2 * v + 1, m, r, x, y, b, c);
    arv[v].soma = (arv[2 * v].soma + arv[2 * v + 1].soma) % MOD;
}

long long consulta(int v, int l, int r, int x, int y) {
    if (y <= l || r <= x) return 0;
    if (x <= l && r <= y) return arv[v].soma;
    int m = (l + r) / 2;
    desce(v, l, m, r);
    return (consulta(2 * v, l, m, x, y) + consulta(2 * v + 1, m, r, x, y)) %
           MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    a.resize(n);
    for (auto& x : a) cin >> x;
    arv.resize(4 * n);
    constroi(1, 0, n);
    while (q--) {
        int tipo, l, r;
        cin >> tipo >> l >> r;
        if (tipo == 0) {
            long long b, c;
            cin >> b >> c;
            muda(1, 0, n, l, r, b, c);
        } else {
            cout << consulta(1, 0, n, l, r) << '\n';
        }
    }
}
