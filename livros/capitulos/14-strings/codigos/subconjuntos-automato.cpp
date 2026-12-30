// Construção de subconjuntos: transforma um autômato NÃO determinístico
// (vários estados possíveis ao mesmo tempo, k <= 63) num determinístico,
// em que cada estado é um CONJUNTO (máscara) de estados do original. Só
// cria os conjuntos alcançáveis: até 2^k, quase sempre bem menos.
struct NFA {
    int k, sigma;                        // estados; letras 0..sigma-1
    ll ini = 0, fim = 0;                 // máscaras: iniciais e finais
    vector<vll> prox;                    // prox[q][c] = máscara de destinos
    NFA(int k, int sigma) : k(k), sigma(sigma), prox(k, vll(sigma, 0)) {}
    void liga(int q, int c, int r) { prox[q][c] |= 1LL << r; }
    ll passo(ll m, int c) const {
        ll r = 0;
        for (; m; m &= m - 1) r |= prox[__builtin_ctzll(m)][c];
        return r;
    }
};
struct DFA {
    vector<vi> prox;                     // estado inicial: 0
    vector<bool> aceita;
};
DFA determiniza(const NFA& a) {
    DFA d;
    map<ll, int> id = {{a.ini, 0}};
    vll fila = {a.ini};
    for (int i = 0; i < sz(fila); i++) {
        ll m = fila[i];
        d.aceita.push_back(m & a.fim);
        d.prox.push_back(vi(a.sigma));
        for (int c = 0; c < a.sigma; c++) {
            ll r = a.passo(m, c);
            auto [it, novo] = id.insert({r, sz(fila)});
            if (novo) fila.push_back(r);
            d.prox[i][c] = it->second;
        }
    }
    return d;
}

// Quantas strings DIFERENTES de tamanho n o autômato aceita, mod p.
ll conta_strings(const DFA& d, int n, ll p) {
    vll dp(sz(d.prox), 0);
    dp[0] = 1 % p;
    while (n--) {
        vll nv(sz(dp), 0);
        for (int q = 0; q < sz(dp); q++)
            for (int r : d.prox[q]) nv[r] = (nv[r] + dp[q]) % p;
        dp = nv;
    }
    ll s = 0;
    for (int q = 0; q < sz(dp); q++) if (d.aceita[q]) s += dp[q];
    return s % p;
}

// Autômato das strings formadas por blocos da lista, em qualquer ordem e
// com repetição, com letras a partir de 'a'. O estado 0 é o limite entre
// blocos; os outros são posições no meio de um bloco.
NFA blocos(const vector<string>& w, int sigma) {
    int k = 1;
    for (auto& s : w) k += sz(s) - 1;
    NFA a(k, sigma);
    a.ini = a.fim = 1;
    int livre = 1;
    for (auto& s : w)
        for (int i = 0, q = 0; i < sz(s); i++) {
            int r = i + 1 == sz(s) ? 0 : livre++;
            a.liga(q, s[i] - 'a', r), q = r;
        }
    return a;
}
