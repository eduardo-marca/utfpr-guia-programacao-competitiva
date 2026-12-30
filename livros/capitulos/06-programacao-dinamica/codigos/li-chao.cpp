// Li Chao tree: retas y = m x + b, com x inteiro em [lo, hi].
// add(m, b) e query(x) = mínimo das retas em x, ambos O(log(hi - lo)).
// Retas e consultas em qualquer ordem; nós criados sob demanda.
// Para máximo, insira (-m, -b) e negue a resposta.
struct LiChao {
    struct Reta {
        ll m = 0, b = LLONG_MAX;              // padrão: reta "infinita"
        ll operator()(ll x) const { return m * x + b; }
    };
    struct No { Reta f; int e = 0, d = 0; };
    vector<No> t;
    ll lo, hi;
    LiChao(ll lo, ll hi) : t(2), lo(lo), hi(hi) {}  // t[0] nulo, t[1] raiz
    void add(ll m, ll b) {
        Reta f{m, b};
        int no = 1;
        ll l = lo, r = hi;
        while (true) {
            ll x = l + (r - l) / 2;
            bool esq = f(l) < t[no].f(l), meio = f(x) < t[no].f(x);
            if (meio) swap(f, t[no].f);       // o nó guarda a melhor em x
            if (l == r) return;
            if (esq != meio) {                // a perdedora só vence antes
                if (!t[no].e) { int k = sz(t); t.emplace_back(); t[no].e = k; }
                no = t[no].e, r = x;
            } else {                          // ... ou só depois de x
                if (!t[no].d) { int k = sz(t); t.emplace_back(); t[no].d = k; }
                no = t[no].d, l = x + 1;
            }
        }
    }
    ll query(ll x) {
        ll res = LLONG_MAX, l = lo, r = hi;
        for (int no = 1; no;) {
            res = min(res, t[no].f(x));
            ll m = l + (r - l) / 2;
            if (x <= m) no = t[no].e, r = m;
            else no = t[no].d, l = m + 1;
        }
        return res;
    }
};
