#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tam;  // union-find

int acha(int v) {
    while (pai[v] != v) v = pai[v] = pai[pai[v]];
    return v;
}

void junta(int a, int b) {
    a = acha(a);
    b = acha(b);
    if (a == b) return;
    if (tam[a] < tam[b]) swap(a, b);
    pai[b] = a;
    tam[a] += tam[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    // Funcionários de 1 a n; idiomas de n + 1 a n + m
    pai.resize(n + m + 1);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n + m + 1, 1);
    bool alguemSabe = false;
    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        while (k--) {
            int idioma;
            cin >> idioma;
            junta(i, n + idioma);
            alguemSabe = true;
        }
    }
    set<int> raizes;  // uma por grupo de funcionários
    for (int i = 1; i <= n; i++) raizes.insert(acha(i));
    int grupos = raizes.size();
    cout << (alguemSabe ? grupos - 1 : n) << '\n';
}
