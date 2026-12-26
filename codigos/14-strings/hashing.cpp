// Hash polinomial de string, módulo o primo 2^61 - 1 e base aleatória
// (resiste a testes anti-hash). Pré-cálculo O(n); hash de substring O(1).
// Hash h(s); h.get(l, r) = hash de s[l..r) (intervalo semiaberto).
const ull MODH = (1ULL << 61) - 1;

ull mulmod(ull a, ull b) {                  // a * b mod 2^61 - 1
    __uint128_t c = (__uint128_t)a * b;
    ull r = (ull)(c & MODH) + (ull)(c >> 61);
    return r >= MODH ? r - MODH : r;
}

ull base_aleatoria() {
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    return rng() % (MODH - 1000) + 500;
}
const ull BASE = base_aleatoria();

struct Hash {
    vector<ull> h, pw;                      // h[i] = hash de s[0..i)
    Hash(const string& s) : h(sz(s) + 1, 0), pw(sz(s) + 1, 1) {
        for (int i = 0; i < sz(s); i++) {
            h[i + 1] = (mulmod(h[i], BASE) + (unsigned char)s[i] + 1) % MODH;
            pw[i + 1] = mulmod(pw[i], BASE);
        }
    }
    ull get(int l, int r) const {           // h[r] - h[l] * BASE^(r-l)
        ull x = h[r] + MODH - mulmod(h[l], pw[r - l]);
        return x >= MODH ? x - MODH : x;
    }
};
