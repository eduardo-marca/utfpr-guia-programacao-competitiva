// Treap implícita: sequência com operações por posição (índices a partir
// de 0), todas O(log n) esperado:
//   insere(p, v): v passa a ocupar a posição p (0 <= p <= tamanho)
//   apaga(p); inverte(l, r): inverte a[l..r]; soma(l, r); somar(l, r, v)
//   seq(): a sequência inteira (O(n)).
// A "chave" de um nó é a sua posição, dada pelo tamanho das subárvores.
// Marcas preguiçosas: inv (inverter os filhos) e ad (somar a todos).
struct TreapImp {
    struct No { ll v, soma; unsigned pri; int tam = 1, e = 0, d = 0;
                bool inv = false; ll ad = 0; };
    vector<No> t{{0, 0, 0, 0}};          // nó 0: nulo, tamanho 0
    int raiz = 0;
    mt19937 rng{20260513};
    void atualiza(int u) {
        t[u].tam = 1 + t[t[u].e].tam + t[t[u].d].tam;
        t[u].soma = t[u].v + t[t[u].e].soma + t[t[u].d].soma;
    }
    void aplica(int u, bool inv, ll ad) {    // marca a subárvore de u
        if (!u) return;
        if (inv) swap(t[u].e, t[u].d), t[u].inv ^= 1;
        t[u].v += ad, t[u].soma += ad * t[u].tam, t[u].ad += ad;
    }
    void desce(int u) {
        aplica(t[u].e, t[u].inv, t[u].ad), aplica(t[u].d, t[u].inv, t[u].ad);
        t[u].inv = false, t[u].ad = 0;
    }
    pair<int, int> split(int u, int k) {     // (primeiros k, resto)
        if (!u) return {0, 0};
        desce(u);
        int esq = t[t[u].e].tam;
        if (esq < k) {
            auto [a, b] = split(t[u].d, k - esq - 1);
            t[u].d = a, atualiza(u);
            return {u, b};
        }
        auto [a, b] = split(t[u].e, k);
        t[u].e = b, atualiza(u);
        return {a, u};
    }
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[a].pri > t[b].pri) {
            desce(a), t[a].d = merge(t[a].d, b), atualiza(a);
            return a;
        }
        desce(b), t[b].e = merge(a, t[b].e), atualiza(b);
        return b;
    }
    void insere(int p, ll v) {
        t.push_back({v, v, (unsigned)rng()});
        auto [a, b] = split(raiz, p);
        raiz = merge(merge(a, sz(t) - 1), b);
    }
    void apaga(int p) {
        auto [a, b] = split(raiz, p);
        raiz = merge(a, split(b, 1).second);
    }
    // separa [l, r], chama f(nó do meio) e junta de volta
    template <class F> void intervalo(int l, int r, F f) {
        auto [a, b] = split(raiz, l);
        auto [m, c] = split(b, r - l + 1);
        f(m);
        raiz = merge(a, merge(m, c));
    }
    void inverte(int l, int r) {
        intervalo(l, r, [&](int m) { aplica(m, true, 0); });
    }
    void somar(int l, int r, ll v) {
        intervalo(l, r, [&](int m) { aplica(m, false, v); });
    }
    ll soma(int l, int r) {
        ll s = 0;
        intervalo(l, r, [&](int m) { s = t[m].soma; });
        return s;
    }
    void percorre(int u, vll& out) {
        if (!u) return;
        desce(u), percorre(t[u].e, out), out.push_back(t[u].v);
        percorre(t[u].d, out);
    }
    vll seq() { vll out; percorre(raiz, out); return out; }
};
