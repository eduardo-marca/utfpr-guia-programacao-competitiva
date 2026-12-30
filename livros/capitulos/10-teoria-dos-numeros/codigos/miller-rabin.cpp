// Teste de primalidade de Miller-Rabin, determinístico para n < 2^64
// (as 7 bases abaixo bastam). O(7 * log n) multiplicações de 128 bits.
using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mulmod(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    for (a %= m; e > 0; e >>= 1, a = mulmod(a, a, m))
        if (e & 1) r = mulmod(r, a, m);
    return r;
}
bool eh_primo(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while (d % 2 == 0) d /= 2, s++;             // n - 1 = d * 2^s, d ímpar
    for (u64 a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        u64 x = powmod(a, d, n);
        if (x == 0 || x == 1 || x == n - 1) continue;   // a = 0 mod n: pula
        bool composto = true;
        for (int i = 1; i < s && composto; i++) {
            x = mulmod(x, x, n);
            if (x == n - 1) composto = false;
        }
        if (composto) return false;             // a é testemunha
    }
    return true;
}
