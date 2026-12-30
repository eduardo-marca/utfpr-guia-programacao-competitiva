// Confere o exercício de papel "papel-fenwick".
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    vll a = {3, 1, 4, 1, 5, 9, 2, 6};
    Fenwick f(8);
    for (int i = 0; i < 8; i++) f.add(i, a[i]);
    // (a) conteúdo de t[1..8]
    assert((f.t == vll{0, 3, 4, 4, 9, 5, 14, 2, 31}));
    // (b) add(4, v) visita os índices internos 5, 6, 8
    vi vis;
    for (int i = 5; i <= 8; i += i & -i) vis.push_back(i);
    assert((vis == vi{5, 6, 8}));
    // (c) soma(7) visita 7, 6, 4 e vale 2 + 14 + 9 = 25
    vis.clear();
    for (int i = 7; i > 0; i -= i & -i) vis.push_back(i);
    assert((vis == vi{7, 6, 4}) && f.soma(7) == 25 && 2 + 14 + 9 == 25);
    // (d) lower_bound(10): prefixos 3 4 8 9 14 -> índice 4
    assert(f.lower_bound(10) == 4 && f.lower_bound(9) == 3);
    // (e) depois de add(2, 5): t[3] e t[4] e t[8] mudam
    f.add(2, 5);
    assert(f.t[3] == 9 && f.t[4] == 14 && f.t[8] == 36);
}
