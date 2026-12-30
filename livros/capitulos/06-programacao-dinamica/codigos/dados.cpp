// Fundamentos (CSES Dice Combinations): de quantas formas a soma n pode
// ser obtida lançando um dado (faces 1..6) várias vezes? A ordem importa.
// Estado: f(s) = número de formas de obter a soma s.
// Transição: f(s) = f(s-1) + ... + f(s-6); base f(0) = 1. O(6n).
const ll MOD = 1000000007;

// (1) De cima para baixo (top-down): recursão + memorização.
ll formas_memo(int s, vll& memo) {
    if (s < 0) return 0;
    if (s == 0) return 1;
    if (memo[s] != -1) return memo[s];       // já calculado
    ll r = 0;
    for (int d = 1; d <= 6; d++) r += formas_memo(s - d, memo);
    return memo[s] = r % MOD;
}

// (2) De baixo para cima (bottom-up): tabela preenchida em ordem.
ll formas_tabela(int n) {
    vll f(n + 1, 0);
    f[0] = 1;
    for (int s = 1; s <= n; s++)
        for (int d = 1; d <= min(6, s); d++) f[s] = (f[s] + f[s - d]) % MOD;
    return f[n];
}
