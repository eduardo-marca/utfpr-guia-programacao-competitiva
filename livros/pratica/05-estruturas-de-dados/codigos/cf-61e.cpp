// Codeforces 61E (Enemy is weak): número de triplas i < j < k com
// a_i > a_j > a_k (valores distintos). Para cada j: (quantos maiores
// antes) * (quantos menores depois), com duas Fenwick sobre os valores
// comprimidos. O(n log n).
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    vi ord(all(a));                     // compressão: a[i] vira 0..n-1
    sort(all(ord));
    for (int& x : a) x = lower_bound(all(ord), x) - ord.begin();
    Fenwick antes(n), depois(n);
    for (int x : a) depois.add(x, 1);
    ll triplas = 0;
    for (int x : a) {
        depois.add(x, -1);
        ll maiores = antes.soma(x + 1, n - 1);     // à esquerda, > a_j
        ll menores = depois.soma(x);               // à direita, < a_j
        triplas += maiores * menores;
        antes.add(x, 1);
    }
    cout << triplas << '\n';
}
