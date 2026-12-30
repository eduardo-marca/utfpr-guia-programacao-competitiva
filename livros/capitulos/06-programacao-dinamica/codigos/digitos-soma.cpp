// Soma dos dígitos de todos os inteiros em [0, x] (x <= 10^16, para o
// total caber em ll). A DP devolve um par (q, s): quantos completamentos
// existem a partir do estado e a soma dos dígitos deles. Um dígito d
// seguido de q completamentos contribui d * q. Zeros à esquerda somam 0,
// então não precisam de estado. O(#dígitos * 10).
ll soma_digitos(ll x) {
    if (x < 0) return 0;
    string s = to_string(x);
    int L = sz(s);
    vector<pll> memo(L, {-1, -1});      // estados livres: só a posição
    function<pll(int, bool)> go = [&](int pos, bool justo) -> pll {
        if (pos == L) return {1, 0};
        if (!justo && memo[pos].first != -1) return memo[pos];
        int lim = justo ? s[pos] - '0' : 9;
        pll r = {0, 0};
        for (int d = 0; d <= lim; d++) {
            auto [q, sm] = go(pos + 1, justo && d == lim);
            r.first += q;
            r.second += sm + d * q;
        }
        if (!justo) memo[pos] = r;
        return r;
    };
    return go(0, true).second;
}
