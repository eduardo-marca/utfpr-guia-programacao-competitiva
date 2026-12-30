// Confere o exercício de papel "papel-precisao".
int main() {
    // (a) 0.1 + 0.2 != 0.3 em double
    assert(0.1 + 0.2 != 0.3);
    assert(fabs(0.1 + 0.2 - 0.3) < 1e-9);
    // (b) coordenadas até 1e9: produto vetorial até 2e9 * 2e9 * 2 = 8e18
    //     cabe em ll (máximo ~9.22e18), mas não em int nem em double exato
    ll c = 2000000000LL * 2000000000LL * 2;
    assert(c == 8000000000000000000LL && c <= LLONG_MAX);
    assert((double)(c + 1) == (double)c);   // double perde a unidade
    // (c) ângulo com acos de um valor que passou de 1 vira nan
    double x = 1.0 + 1e-15;
    assert(std::isnan(acos(x)));
    assert(!std::isnan(acos(min(1.0, x))));
}
