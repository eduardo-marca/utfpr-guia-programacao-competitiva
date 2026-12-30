// Truque de Aliens (relaxação lagrangiana). Seja g(k) o melhor valor
// (máximo) usando EXATAMENTE k itens, com g côncava em k. resolve(lam)
// devolve {max de valor - lam * itens, itens}, sem limite de itens e,
// nos empates, com o MENOR número de itens. lo e hi devem cercar as
// inclinações g(k) - g(k-1) (lo <= todas, hi > todas).
// Custo: O(log(hi - lo)) chamadas de resolve.
template <class F> ll aliens(int k, ll lo, ll hi, F resolve) {
    while (lo < hi) {                // menor lam com itens(lam) <= k
        ll lam = lo + (hi - lo) / 2;
        if (resolve(lam).second <= k) hi = lam;
        else lo = lam + 1;
    }
    return resolve(lo).first + lo * k;
}
// Exemplo: maior soma de exatamente k elementos de a, sem dois vizinhos
// (exige 2k - 1 <= n). Cada resolve é uma DP O(n): total O(n log C).
ll k_nao_vizinhos(const vll& a, int k) {
    ll C = 1;
    for (ll x : a) C += abs(x);
    auto resolve = [&](ll lam) {     // pares (valor, -itens): max desempata
        pll sem = {0, 0}, com = {LLONG_MIN / 4, 0};    // com: pegou a[i]
        for (ll x : a) {
            pll nc = {sem.first + x - lam, sem.second - 1};
            sem = max(sem, com), com = nc;
        }
        pll r = max(sem, com);
        return pair<ll, int>{r.first, (int)-r.second};
    };
    return aliens(k, -2 * C, 2 * C, resolve);
}
