// Treap: árvore binária de busca com prioridades aleatórias (heap nas
// prioridades), altura O(log n) esperada. Multiconjunto de chaves:
// insere(x), apaga(x) (uma cópia), menores(x) = quantas chaves < x,
// kth(k) = k-ésima menor (k a partir de 0, k < tamanho).
// Tudo O(log n) esperado. Nós num vetor; o índice 0 é a árvore vazia.
struct Treap {
    struct No { ll x; unsigned pri; int tam = 1, e = 0, d = 0; };
    vector<No> t{{0, 0, 0}};             // nó 0: nulo, tamanho 0
    int raiz = 0;
    mt19937 rng{20260513};
    void atualiza(int u) { t[u].tam = 1 + t[t[u].e].tam + t[t[u].d].tam; }
    pair<int, int> split(int u, ll x) {  // (chaves < x, chaves >= x)
        if (!u) return {0, 0};
        if (t[u].x < x) {
            auto [a, b] = split(t[u].d, x);
            t[u].d = a, atualiza(u);
            return {u, b};
        }
        auto [a, b] = split(t[u].e, x);
        t[u].e = b, atualiza(u);
        return {a, u};
    }
    int merge(int a, int b) {            // chaves de a <= chaves de b
        if (!a || !b) return a ? a : b;
        if (t[a].pri > t[b].pri) {
            t[a].d = merge(t[a].d, b), atualiza(a);
            return a;
        }
        t[b].e = merge(a, t[b].e), atualiza(b);
        return b;
    }
    void insere(ll x) {
        t.push_back({x, (unsigned)rng()});
        auto [a, b] = split(raiz, x);
        raiz = merge(merge(a, sz(t) - 1), b);
    }
    void apaga(ll x) {
        auto [a, b] = split(raiz, x);
        auto [m, c] = split(b, x + 1);   // m: as cópias de x
        if (m) m = merge(t[m].e, t[m].d);
        raiz = merge(a, merge(m, c));
    }
    int menores(ll x) {
        int r = 0;
        for (int u = raiz; u;)
            if (t[u].x < x) r += t[t[u].e].tam + 1, u = t[u].d;
            else u = t[u].e;
        return r;
    }
    ll kth(int k) {
        int u = raiz;
        while (true) {
            int esq = t[t[u].e].tam;
            if (k < esq) u = t[u].e;
            else if (k == esq) return t[u].x;
            else k -= esq + 1, u = t[u].d;
        }
    }
};
