#include <bits/stdc++.h>
using namespace std;

struct No { int esq, dir, qtd; };
vector<No> nos;  // nos[0] é a árvore vazia: aponta para ela mesma

// Cria uma versão nova de "no" com mais um elemento na posição p.
int inserir(int no, int l, int r, int p) {
    int novo = nos.size();
    nos.push_back(nos[no]);
    nos[novo].qtd++;
    if (l == r) return novo;
    int m = (l + r) / 2;
    if (p <= m) {
        int filho = inserir(nos[no].esq, l, m, p);
        nos[novo].esq = filho;
    } else {
        int filho = inserir(nos[no].dir, m + 1, r, p);
        nos[novo].dir = filho;
    }
    return novo;
}

// k-ésimo menor entre os elementos que estão em b e não estão em a
int kesimo(int a, int b, int l, int r, int k) {
    while (l < r) {
        int m = (l + r) / 2;
        int naEsquerda = nos[nos[b].esq].qtd - nos[nos[a].esq].qtd;
        if (k <= naEsquerda) {
            a = nos[a].esq;
            b = nos[b].esq;
            r = m;
        } else {
            k -= naEsquerda;
            a = nos[a].dir;
            b = nos[b].dir;
            l = m + 1;
        }
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> valores = a;
    sort(valores.begin(), valores.end());

    nos.reserve(20 * n);
    nos.push_back({0, 0, 0});
    vector<int> raiz(n + 1, 0);  // raiz[i]: versão com os i primeiros
    for (int i = 0; i < n; i++) {
        int p = lower_bound(valores.begin(), valores.end(), a[i])
                - valores.begin();
        raiz[i + 1] = inserir(raiz[i], 0, n - 1, p);
    }
    while (m--) {
        int i, j, k;
        cin >> i >> j >> k;
        cout << valores[kesimo(raiz[i - 1], raiz[j], 0, n - 1, k)] << '\n';
    }
}
