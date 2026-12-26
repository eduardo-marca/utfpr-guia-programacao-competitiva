#include "phi.cpp"
#include "fatoracao.cpp"
#include "log-discreto.cpp"
// Ordem multiplicativa, raiz primitiva e raiz k-ésima discreta.
// m <= ~1e9 (produtos em long long). Fatoração por divisão: O(sqrt m).
// ordem(a, m): menor t > 0 com a^t = 1 (mod m); exige mdc(a, m) = 1.
// O(sqrt m + log^2 m). A ordem sempre divide phi(m).
ll ordem(ll a, ll m) {
    ll t = phi(m);
    for (auto [p, e] : fatora(t))               // tira primos enquanto der
        while (t % p == 0 && pot_mod(a, t / p, m) == 1) t /= p;
    return t;
}
// raiz_primitiva(m): g com ordem phi(m), ou -1 (só existe para m = 1,
// 2, 4, p^k e 2 p^k, p primo ímpar). Testa g = 1, 2, ...: g é raiz se
// g^(phi/q) != 1 para todo primo q | phi. Quando existe, a menor raiz
// é pequena (poucos testes); quando não existe, o laço vai até m.
ll raiz_primitiva(ll m) {
    if (m == 1) return 0;
    ll ph = phi(m);
    auto f = fatora(ph);
    for (ll g = 1; g < m; g++) {
        if (gcd(g, m) != 1) continue;
        bool ok = true;
        for (auto [q, e] : f) ok = ok && pot_mod(g, ph / q, m) != 1;
        if (ok) return g;
    }
    return -1;
}
// raiz_k(k, a, p): algum x com x^k = a (mod p), p primo, ou -1.
// Com g primitiva e x = g^y: (g^k)^y = a, um logaritmo discreto.
ll raiz_k(ll k, ll a, ll p) {
    a %= p;
    if (a == 0) return 0;
    ll g = raiz_primitiva(p), y = log_discreto(pot_mod(g, k, p), a, p);
    return y == -1 ? -1 : pot_mod(g, y, p);
}
