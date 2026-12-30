// Confere as contas do exercício de papel "papel-hash".
int main() {
    // (a) pares entre 1e6 strings: ~5e11; colisões esperadas com
    //     módulo 1e9+7: 5e11 / 1e9 = 500
    double pares = 1e6 * (1e6 - 1) / 2;
    assert(fabs(pares / 1000000007.0 - 499.99) < 0.1);
    // (b) com 2^61 - 1: ~2e-7
    assert(pares / 2305843009213693951.0 < 3e-7);
    // (c) 1e5 comparações de dois hashes com 1e9+7: ~1e-4
    assert(1e5 / 1000000007.0 < 2e-4);
}
