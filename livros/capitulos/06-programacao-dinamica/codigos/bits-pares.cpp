// Pares (a, b) com 0 <= a <= A, 0 <= b <= B e a & b == 0 (equivale a
// a + b == a ^ b: a soma não tem "vai um"). DP nos bits, do mais alto ao
// mais baixo, com um "justo" para cada número. O(62 * 4 * 4).
// O total chega a 3^(#bits): cabe em ll para A, B < 2^39.
ll pares(ll A, ll B) {
    if (A < 0 || B < 0) return 0;
    ll memo[62][2][2];
    memset(memo, -1, sizeof memo);
    function<ll(int, bool, bool)> go = [&](int i, bool ja, bool jb) -> ll {
        if (i < 0) return 1;
        ll& r = memo[i][ja][jb];
        if (r != -1) return r;
        r = 0;
        int la = ja ? (A >> i & 1) : 1, lb = jb ? (B >> i & 1) : 1;
        for (int x = 0; x <= la; x++)
            for (int y = 0; y <= lb; y++) if (!(x & y))
                r += go(i - 1, ja && x == la, jb && y == lb);
        return r;
    };
    return go(61, true, true);
}
