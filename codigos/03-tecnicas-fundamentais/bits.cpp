// Máscaras de bits: um inteiro representa um subconjunto de {0, ..., 63};
// o elemento i pertence ao conjunto se o bit i está ligado.
bool tem(ll m, int i) { return m >> i & 1; }
ll liga(ll m, int i) { return m | (1LL << i); }
ll desliga(ll m, int i) { return m & ~(1LL << i); }
ll inverte(ll m, int i) { return m ^ (1LL << i); }
ll menor_bit(ll m) { return m & -m; }   // potência de 2 do bit 1 mais baixo

// Visita todos os subconjuntos de {0, ..., n-1}: O(2^n).
template <class F>
void para_cada_subconjunto(int n, F f) {
    for (int m = 0; m < (1 << n); m++) f(m);
}

// Visita todas as submáscaras de m, incluindo m e 0: O(2^popcount(m)).
template <class F>
void para_cada_submascara(int m, F f) {
    for (int s = m;; s = (s - 1) & m) {
        f(s);
        if (s == 0) break;
    }
}
