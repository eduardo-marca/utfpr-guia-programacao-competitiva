// Base XOR (eliminação em GF(2)) para números de até B bits. Mantém no
// máximo B vetores, base[i] com bit mais alto i. O(B) por operação.
struct BaseXor {
    static const int B = 60;
    ll base[B] = {};
    int tam = 0;                                // dimensão (posto)
    bool insere(ll x) {                         // false se já era gerado
        for (int i = B - 1; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!base[i]) { base[i] = x, tam++; return true; }
            x ^= base[i];
        }
        return false;
    }
    bool gera(ll x) {                           // x é XOR de algum subconjunto?
        for (int i = B - 1; i >= 0; i--)
            if (x >> i & 1) {
                if (!base[i]) return false;
                x ^= base[i];
            }
        return true;
    }
    ll maximo() {                               // maior XOR de subconjunto
        ll r = 0;
        for (int i = B - 1; i >= 0; i--) r = max(r, r ^ base[i]);
        return r;
    }
};
