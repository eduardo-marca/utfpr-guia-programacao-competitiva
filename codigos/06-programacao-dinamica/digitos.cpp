// DP em dígitos (CSES Counting Numbers): quantos inteiros em [0, x] não
// têm dois dígitos vizinhos iguais. Estado: (posição, último dígito,
// "ainda igual ao prefixo de x?" (justo), "só zeros à esquerda até
// agora?"). O(#dígitos * 10 * 10). Para [a, b]: conta(b) - conta(a - 1).
ll conta(ll x) {
    if (x < 0) return 0;
    string s = to_string(x);
    int L = sz(s);
    // memo[pos][ultimo] só para estados livres (não justos, já começou)
    vector<vll> memo(L, vll(10, -1));
    function<ll(int, int, bool, bool)> go =
        [&](int pos, int ult, bool justo, bool zeros) -> ll {
        if (pos == L) return 1;
        bool livre = !justo && !zeros;
        if (livre && memo[pos][ult] != -1) return memo[pos][ult];
        int lim = justo ? s[pos] - '0' : 9;
        ll r = 0;
        for (int d = 0; d <= lim; d++) {
            if (!zeros && d == ult) continue;       // dois vizinhos iguais
            bool nz = zeros && d == 0;              // continua sem começar
            r += go(pos + 1, d, justo && d == lim, nz);
        }
        if (livre) memo[pos][ult] = r;
        return r;
    };
    return go(0, 0, true, true);
}
