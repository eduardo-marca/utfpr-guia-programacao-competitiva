// Confere as contas do exercício de papel "papel-custos".
int main() {
    ll n = 100000;
    assert(n * (n + 1) / 2 == 5000050000LL);   // (a), (c), (d): ~5e9
    assert((ll)(n * log2(n)) == 1660964);      // (b), (e): ~1,7e6
    // (f) n = 1e5 consultas lower_bound(all(s), x) num set de 1e5: 1e10
    assert(n * n == 10000000000LL);
}
