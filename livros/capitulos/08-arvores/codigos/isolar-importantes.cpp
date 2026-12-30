// Exemplo de árvore virtual (CF 613D, Kingdom and its Cities): menor nº
// de vértices NÃO importantes a remover para que nenhum par de vértices
// importantes fique conectado; -1 se dois importantes são vizinhos.
// O(k log n) por consulta, k = nº de importantes (distintos).
#include "arvore-virtual.cpp"
int isolar(ArvoreVirtual& av, const vi& imp) {
    auto [vs, pai] = av.constroi(imp);
    int m = sz(vs), res = 0;
    vi eh(m, 0), cnt(m, 0);     // cnt: filhos que levam um importante acima
    for (int v : imp) eh[av.indice(vs, v)] = 1;
    for (int i = 1; i < m; i++)
        if (eh[i] && eh[pai[i]] &&
            av.L.prof[vs[i]] == av.L.prof[vs[pai[i]]] + 1) return -1;
    for (int i = m - 1; i >= 0; i--) {          // filhos antes dos pais
        bool leva;
        if (eh[i]) res += cnt[i], leva = true;  // corta cada filho que leva
        else if (cnt[i] >= 2) res++, leva = false;  // remove o próprio vs[i]
        else leva = cnt[i] == 1;
        if (i > 0 && leva) cnt[pai[i]]++;
    }
    return res;
}
