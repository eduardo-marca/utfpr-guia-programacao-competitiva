// Segment tree persistente de somas: cada add cria uma nova versão sem
// alterar as antigas (copia só os O(log n) nós do caminho).
// Posições em [0, n). A versão vazia (tudo 0) é a raiz 0.
//   int r2 = st.add(r1, i, v);  // nova versão: a de r1 com a[i] += v
//   st.query(r, l, r2)          // soma de a[l..r2] na versão de raiz r
//   st.kth(ra, rb, k)           // menor i com soma(rb) - soma(ra) de
//                               // [0..i] > k (k-ésimo menor, ver texto)
// Cada operação O(log n); memória O(n + q log n) nós.
struct SegPersistente {
    struct No { ll s; int e, d; };
    int n;
    vector<No> t{{0, 0, 0}};      // nó 0: árvore vazia, filhos dela mesma
    SegPersistente(int n) : n(n) {}
    int add(int no, int l, int r, int i, ll v) {
        t.push_back(t[no]);       // copia o nó; o original fica intacto
        int k = sz(t) - 1;
        t[k].s += v;
        if (l < r) {
            int m = (l + r) / 2;
            if (i <= m) { int c = add(t[k].e, l, m, i, v); t[k].e = c; }
            else { int c = add(t[k].d, m + 1, r, i, v); t[k].d = c; }
        }
        return k;
    }
    ll query(int no, int l, int r, int ql, int qr) {
        if (!no || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[no].s;
        int m = (l + r) / 2;
        return query(t[no].e, l, m, ql, qr) +
               query(t[no].d, m + 1, r, ql, qr);
    }
    int kth(int a, int b, int l, int r, ll k) {   // desce pela diferença
        if (l == r) return l;
        int m = (l + r) / 2;
        ll esq = t[t[b].e].s - t[t[a].e].s;
        if (k < esq) return kth(t[a].e, t[b].e, l, m, k);
        return kth(t[a].d, t[b].d, m + 1, r, k - esq);
    }
    int add(int raiz, int i, ll v) { return add(raiz, 0, n - 1, i, v); }
    ll query(int raiz, int l, int r) { return query(raiz, 0, n - 1, l, r); }
    int kth(int ra, int rb, ll k) { return kth(ra, rb, 0, n - 1, k); }
};
