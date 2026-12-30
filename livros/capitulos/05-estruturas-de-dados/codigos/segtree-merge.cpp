// Merge de segment trees dinâmicas: cada raiz é um multiconjunto de
// valores em [0, C). junta(a, b) une os dois e devolve a raiz nova; as
// árvores a e b deixam de existir. Começando com m elementos soltos,
// TODAS as junções custam, somadas, O(m log C). Nó 0 = árvore vazia.
struct SegJunta {
    struct No { int cnt = 0, e = 0, d = 0; };
    vector<No> t;
    int C;
    SegJunta(int C) : t(1), C(C) {}
    int cria(int x) { return cria(x, 0, C - 1); }   // {x}
    int cria(int x, int l, int r) {
        int no = sz(t);
        t.push_back({1, 0, 0});
        if (l == r) return no;
        int m = (l + r) / 2;
        int f = x <= m ? cria(x, l, m) : cria(x, m + 1, r);
        (x <= m ? t[no].e : t[no].d) = f;
        return no;
    }
    int junta(int a, int b) {
        if (!a || !b) return a + b;                 // um deles é vazio
        t[a].cnt += t[b].cnt;                       // folha: só isto
        t[a].e = junta(t[a].e, t[b].e);
        t[a].d = junta(t[a].d, t[b].d);
        return a;
    }
    int kesimo(int no, int k) {       // k-ésimo menor, 0 <= k < t[no].cnt
        int l = 0, r = C - 1;
        while (l < r) {
            int m = (l + r) / 2, q = t[t[no].e].cnt;
            if (k < q) no = t[no].e, r = m;
            else k -= q, no = t[no].d, l = m + 1;
        }
        return l;
    }
    int menores(int no, int x) {      // quantos elementos são < x
        int l = 0, r = C - 1, s = 0;
        if (x > r) return t[no].cnt;
        while (no && l < r) {
            int m = (l + r) / 2;
            if (x <= m) no = t[no].e, r = m;
            else s += t[t[no].e].cnt, no = t[no].d, l = m + 1;
        }
        return s;
    }
};

// Para cada vértice v de uma árvore, o k[v]-ésimo menor valor (a partir
// de 0) da subárvore de v, ou -1. pai[raiz] = -1. O(n log C).
vi kesimo_subarvore(const vi& pai, const vi& valor, int C, const vi& k) {
    int n = sz(pai);
    vi filhos(n, 0), raiz(n), res(n, -1), fila;
    for (int p : pai) if (p != -1) filhos[p]++;
    SegJunta s(C);
    for (int v = 0; v < n; v++) {
        raiz[v] = s.cria(valor[v]);
        if (!filhos[v]) fila.push_back(v);
    }
    for (int i = 0; i < n; i++) {                   // folhas primeiro
        int v = fila[i], p = pai[v];
        if (k[v] < s.t[raiz[v]].cnt) res[v] = s.kesimo(raiz[v], k[v]);
        if (p == -1) continue;
        raiz[p] = s.junta(raiz[p], raiz[v]);
        if (!--filhos[p]) fila.push_back(p);
    }
    return res;
}
