// Crivo segmentado: primos no intervalo [L, R], com R até ~1e12 e
// R - L até ~1e7. Usa os primos até sqrt(R).
// O((R - L + 1) log log R + sqrt(R) log log sqrt(R)).
vll primos_intervalo(ll L, ll R) {
    ll lim = sqrtl(R);
    while (lim * lim > R) lim--;
    while ((lim + 1) * (lim + 1) <= R) lim++;
    vector<bool> peq(lim + 1, true);        // crivo simples até sqrt(R)
    vll base;
    for (ll i = 2; i <= lim; i++)
        if (peq[i]) {
            base.push_back(i);
            for (ll j = i * i; j <= lim; j += i) peq[j] = false;
        }
    vector<bool> eh(R - L + 1, true);       // eh[i] <=> L + i é primo
    for (ll p : base)
        for (ll j = max(p * p, (L + p - 1) / p * p); j <= R; j += p)
            eh[j - L] = false;
    vll res;
    for (ll x = max(L, 2LL); x <= R; x++)
        if (eh[x - L]) res.push_back(x);
    return res;
}
