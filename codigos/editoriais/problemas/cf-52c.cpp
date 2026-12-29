#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n;
vector<ll> menor, soma;  // soma: valor pendente para o nó inteiro

void construir(int no, int l, int r, const vector<ll>& a) {
    if (l == r) {
        menor[no] = a[l];
        return;
    }
    int m = (l + r) / 2;
    construir(2 * no, l, m, a);
    construir(2 * no + 1, m + 1, r, a);
    menor[no] = min(menor[2 * no], menor[2 * no + 1]);
}

void somar(int no, int l, int r, int i, int j, ll v) {
    if (j < l || r < i) return;
    if (i <= l && r <= j) {
        menor[no] += v;
        soma[no] += v;
        return;
    }
    int m = (l + r) / 2;
    somar(2 * no, l, m, i, j, v);
    somar(2 * no + 1, m + 1, r, i, j, v);
    menor[no] = min(menor[2 * no], menor[2 * no + 1]) + soma[no];
}

ll minimo(int no, int l, int r, int i, int j) {
    if (j < l || r < i) return LLONG_MAX / 2;
    if (i <= l && r <= j) return menor[no];
    int m = (l + r) / 2;
    return soma[no] + min(minimo(2 * no, l, m, i, j),
                          minimo(2 * no + 1, m + 1, r, i, j));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    menor.assign(4 * n, 0);
    soma.assign(4 * n, 0);
    construir(1, 0, n - 1, a);

    int m;
    cin >> m;
    string linha;
    getline(cin, linha);  // resto da linha do m
    while (m--) {
        getline(cin, linha);
        istringstream campos(linha);
        int lf, rg;
        ll v;
        campos >> lf >> rg;
        bool inc = bool(campos >> v);  // há um terceiro número?

        // um intervalo que dá a volta vira dois intervalos comuns
        vector<pair<int, int>> partes;
        if (lf <= rg) partes = {{lf, rg}};
        else partes = {{lf, n - 1}, {0, rg}};

        ll resp = LLONG_MAX;
        for (auto [i, j] : partes) {
            if (inc) somar(1, 0, n - 1, i, j, v);
            else resp = min(resp, minimo(1, 0, n - 1, i, j));
        }
        if (!inc) cout << resp << '\n';
    }
}
