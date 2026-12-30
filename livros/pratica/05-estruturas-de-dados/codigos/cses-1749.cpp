// CSES 1749 (List Removals): remove os elementos pela posição ATUAL na
// lista. Fenwick com 1 em cada posição presente: o p-ésimo presente é o
// menor i com prefixo >= p (lower_bound da Fenwick). O(n log n).
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi x(n);
    for (int& v : x) cin >> v;
    Fenwick f(n);
    for (int i = 0; i < n; i++) f.add(i, 1);
    for (int j = 0; j < n; j++) {
        int p;
        cin >> p;
        int i = f.lower_bound(p);       // posição original do p-ésimo
        f.add(i, -1);
        cout << x[i] << " \n"[j == n - 1];
    }
}
