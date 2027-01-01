#include <bits/stdc++.h>
using namespace std;

struct No {
    long long zeros = 0, uns = 0;
    long long inv = 0;      // pares (1 antes, 0 depois)
    long long inv_rev = 0;  // pares (0 antes, 1 depois)
    bool vira = false;      // falta virar os filhos?
};

vector<No> arv;
vector<int> a;

No junta(const No& e, const No& d) {
    No r;
    r.zeros = e.zeros + d.zeros;
    r.uns = e.uns + d.uns;
    r.inv = e.inv + d.inv + e.uns * d.zeros;
    r.inv_rev = e.inv_rev + d.inv_rev + e.zeros * d.uns;
    return r;
}

void aplica(int v) {  // vira todos os bits do nó v
    swap(arv[v].zeros, arv[v].uns);
    swap(arv[v].inv, arv[v].inv_rev);
    arv[v].vira = !arv[v].vira;
}

void desce(int v) {
    if (arv[v].vira) {
        aplica(2 * v);
        aplica(2 * v + 1);
        arv[v].vira = false;
    }
}

void constroi(int v, int l, int r) {
    if (l == r) {
        if (a[l] == 0) arv[v].zeros = 1;
        else arv[v].uns = 1;
        return;
    }
    int m = (l + r) / 2;
    constroi(2 * v, l, m);
    constroi(2 * v + 1, m + 1, r);
    arv[v] = junta(arv[2 * v], arv[2 * v + 1]);
}

void vira(int v, int l, int r, int x, int y) {
    if (y < l || r < x) return;
    if (x <= l && r <= y) {
        aplica(v);
        return;
    }
    desce(v);
    int m = (l + r) / 2;
    vira(2 * v, l, m, x, y);
    vira(2 * v + 1, m + 1, r, x, y);
    arv[v] = junta(arv[2 * v], arv[2 * v + 1]);
}

No consulta(int v, int l, int r, int x, int y) {
    if (y < l || r < x) return No();
    if (x <= l && r <= y) return arv[v];
    desce(v);
    int m = (l + r) / 2;
    return junta(consulta(2 * v, l, m, x, y),
                 consulta(2 * v + 1, m + 1, r, x, y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    a.resize(n);
    for (int& x : a) cin >> x;
    arv.resize(4 * n);
    constroi(1, 0, n - 1);
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1) vira(1, 0, n - 1, l - 1, r - 1);
        else cout << consulta(1, 0, n - 1, l - 1, r - 1).inv << '\n';
    }
}
