#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tamanho;

// Representante da componente de v.
int acha(int v) {
    while (pai[v] != v) {
        pai[v] = pai[pai[v]];  // encurta o caminho para as próximas buscas
        v = pai[v];
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);
    tamanho.assign(n + 1, 1);

    int componentes = n, maior = 1;
    while (m--) {
        int a, b;
        cin >> a >> b;
        a = acha(a);
        b = acha(b);
        if (a != b) {
            if (tamanho[a] < tamanho[b]) swap(a, b);
            pai[b] = a;  // a componente menor entra na maior
            tamanho[a] += tamanho[b];
            componentes--;
            maior = max(maior, tamanho[a]);
        }
        cout << componentes << ' ' << maior << '\n';
    }
}
