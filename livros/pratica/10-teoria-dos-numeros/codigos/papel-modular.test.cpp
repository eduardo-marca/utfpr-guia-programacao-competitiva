// Confere o exercício de papel "papel-modular".
int main() {
    const ll P = 1000000007;
    // (a) (a - b) % P com a < b dá negativo em C++
    ll a = 3, b = 5;
    assert((a - b) % P == -2 && ((a - b) % P + P) % P == 1000000005);
    // (b) dividir antes de reduzir: (10 / 4) % P != 10 * inv(4) % P
    auto pot = [&](ll x, ll e) {
        ll r = 1;
        for (x %= P; e; e >>= 1, x = x * x % P) if (e & 1) r = r * x % P;
        return r;
    };
    assert(10 / 4 == 2 && 10 * pot(4, P - 2) % P == 500000006);
    assert(500000006 * 4 % P == 10);
    // (c) produto de dois valores < P cabe em long long, mas não em int
    assert((P - 1) * (P - 1) == 1000000012000000036LL);
    assert((P - 1) * (P - 1) > (ll)INT_MAX);
    // (d) inverso de 6 módulo 9 não existe (mdc 3); módulo 7 é 6
    assert(gcd(6, 9) == 3 && 6 * 6 % 7 == 1);
    // (e) C(10, 3) = 120 = 10! / (3! 7!), e 120 % 7 = 1
    assert(3628800 / (6 * 5040) == 120 && 120 % 7 == 1);
    //     10! % 7 = 0: a divisão por fatoriais módulo 7 quebra
    assert(3628800 % 7 == 0);
}
