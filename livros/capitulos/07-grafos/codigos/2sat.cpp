// 2-SAT: n variáveis booleanas, cláusulas com 2 literais. Literal: x
// verdadeiro = 2x, x falso = 2x+1 (use lit(x, valor)). resolve() devolve
// false se insatisfazível; senão valor[x] tem uma solução. O(n + m).
// Requer o SCC de Tarjan (scc.cpp).
#include "scc.cpp"

struct TwoSat {
    int n;
    vector<vi> adj;
    vector<bool> valor;
    TwoSat(int n) : n(n), adj(2 * n) {}
    static int lit(int x, bool v) { return 2 * x + !v; }
    void implica(int a, int b) {        // a => b, e também !b => !a
        adj[a].push_back(b), adj[b ^ 1].push_back(a ^ 1);
    }
    void ou(int a, int b) { implica(a ^ 1, b); }          // a ou b
    void forca(int a) { implica(a ^ 1, a); }              // a verdadeiro
    void xou(int a, int b) { ou(a, b), ou(a ^ 1, b ^ 1); } // exatamente um
    void igual(int a, int b) { implica(a, b), implica(b, a); }
    void no_maximo_um(int a, int b) { ou(a ^ 1, b ^ 1); }
    bool resolve() {
        SCC s(adj);
        valor.assign(n, false);
        for (int x = 0; x < n; x++) {
            if (s.comp[2 * x] == s.comp[2 * x + 1]) return false;
            // Tarjan numera em ordem topológica inversa: escolhe o literal
            // cuja componente vem depois na ordem topológica
            valor[x] = s.comp[2 * x] < s.comp[2 * x + 1];
        }
        return true;
    }
};
