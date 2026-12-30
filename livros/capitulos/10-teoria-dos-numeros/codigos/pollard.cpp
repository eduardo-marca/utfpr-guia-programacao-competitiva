#include "miller-rabin.cpp"
// Fatoração com o rho de Pollard, para n < 2^64.
// rho(n): um divisor não trivial de n composto, em O(n^(1/4)) passos
// esperados. fatorar(n): fatores primos de n, com repetição, ordenados.
// Adaptado do KACTL (domínio público, CC0).
u64 rho(u64 n) {
    if (n % 2 == 0) return 2;
    u64 x = 0, y = 0, c = 0, prod = 2, q;
    auto f = [&](u64 v) { return (mulmod(v, v, n) + c) % n; };
    // tartaruga x anda 1 passo, lebre y anda 2; os |x - y| são
    // acumulados em prod e o mdc só é calculado a cada 40 passos
    for (int it = 1; it % 40 || gcd(prod, n) == 1; it++) {
        if (x == y) x = ++c, y = f(x);          // ciclo inútil: troca c
        if ((q = mulmod(prod, max(x, y) - min(x, y), n))) prod = q;
        x = f(x), y = f(f(y));
    }
    return gcd(prod, n);
}
void fatorar(u64 n, vector<u64>& fat) {
    if (n == 1) return;
    if (eh_primo(n)) { fat.push_back(n); return; }
    u64 d = rho(n);
    fatorar(d, fat), fatorar(n / d, fat);
}
vector<u64> fatorar(u64 n) {
    vector<u64> fat;
    fatorar(n, fat);
    sort(all(fat));
    return fat;
}
