// DP em dígitos binários com blocos livres: y < n se, no primeiro bit
// (do mais alto) em que diferem, n tem 1 e y tem 0; abaixo dele, os i
// bits de y são livres (2^i valores). n >= 0. O(log n).
//   uns_ate(n):      total de bits 1 em todos os inteiros de [0, n]
//   com_k_uns(n, k): quantos y em [0, n] têm exatamente k bits 1
ll binom(int n, int k) {                     // C(n, k) para n < 64
    static ll C[64][64];
    static bool feito = false;
    if (!feito) {
        for (int i = 0; i < 64; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= i; j++) C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
        feito = true;
    }
    return (k < 0 || k > n) ? 0 : C[n][k];
}
ll uns_ate(ll n) {
    if (n < 0) return 0;
    ll tot = 0;
    int acima = 0;                           // bits 1 de n acima de i
    for (int i = 62; i >= 0; i--) if (n >> i & 1) {
        tot += (ll)acima << i;               // bits fixos, em 2^i números
        if (i) tot += (ll)i << (i - 1);      // bits livres: metade é 1
        acima++;
    }
    return tot + acima;                      // o próprio n
}
ll com_k_uns(ll n, int k) {
    if (n < 0) return 0;
    ll tot = 0;
    int acima = 0;
    for (int i = 62; i >= 0; i--) if (n >> i & 1) {
        tot += binom(i, k - acima);          // faltam k - acima uns em i bits
        acima++;
    }
    return tot + (acima == k);
}
