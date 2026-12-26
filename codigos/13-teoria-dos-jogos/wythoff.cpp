// Jogo de Wythoff: duas pilhas; uma jogada tira qualquer quantidade de uma
// pilha ou a mesma quantidade das duas. Com x <= y e k = y - x, a posição
// é perdedora (P) se e só se x = floor(k * phi), phi = (1 + sqrt 5) / 2.
// Tudo em inteiros, exato para x, y até 1e18. O(log^2) por jogada.
ll isqrt128(__int128 v) {                     // floor(sqrt(v))
    ll r = sqrtl((long double)v);
    while ((__int128)r * r > v) r--;
    while ((__int128)(r + 1) * (r + 1) <= v) r++;
    return r;
}
// a_k = floor(k phi) = floor((k + floor(k sqrt 5)) / 2); b_k = a_k + k
ll wythoff_a(ll k) { return (k + isqrt128((__int128)5 * k * k)) / 2; }
bool wythoff_perde(ll x, ll y) {
    if (x > y) swap(x, y);
    return x == wythoff_a(y - x);
}
// Jogada vencedora: as pilhas que devem ficar, ou {-1, -1} se não há.
pll wythoff_jogada(ll x, ll y) {
    bool troca = x > y;
    if (troca) swap(x, y);
    ll k = y - x, a = wythoff_a(k);
    pll r = {-1, -1};
    if (x > a) r = {a, a + k};                // tira x - a das duas
    else if (x < a) {        // x é a_j ou b_j com j < k: muda só o y
        ll lo = 0, hi = k;                    // maior j com a_j <= x
        while (lo < hi) {
            ll m = (lo + hi + 1) / 2;
            if (wythoff_a(m) <= x) lo = m; else hi = m - 1;
        }
        if (wythoff_a(lo) == x) r = {x, x + lo};      // y vira b_j
        else {
            lo = 0, hi = x;                   // j com b_j = a_j + j = x
            while (lo < hi) {
                ll m = (lo + hi) / 2;
                if (wythoff_a(m) + m < x) lo = m + 1; else hi = m;
            }
            r = {x, wythoff_a(lo)};                   // y vira a_j
        }
    }
    if (troca && r.first != -1) swap(r.first, r.second);
    return r;
}
