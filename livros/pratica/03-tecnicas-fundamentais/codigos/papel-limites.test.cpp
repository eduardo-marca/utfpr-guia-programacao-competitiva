// Confere as contas do exercício de papel "papel-limites".
int main() {
    ll n = 200000;
    assert(n * (n - 1) / 2 == 19999900000LL);               // (a) ~2e10
    assert(5000LL * 4999 / 2 == 12497500);                  // (b) ~1,25e7
    assert((1LL << 20) * 20 == 20971520);                   // (c) ~2,1e7
    assert((1LL << 40) == 1099511627776LL);                 // (d) ~1,1e12
    assert((1LL << 20) == 1048576);                         //     metade
    int it = 0;                                             // (e)
    for (ll lo = 1, hi = (ll)1e18; lo < hi; it++) {
        ll mid = lo + (hi - lo) / 2;
        hi = mid;  // o pior caso tem no máximo ceil(log2(1e18)) passos
    }
    assert(it <= 60 && (ll)ceil(log2(1e18)) == 60);
    assert(60LL * 200000 == 12000000);                      //     1,2e7
    assert((ll)sqrt(1e5) == 316 && 100000LL * 316 == 31600000);  // (f)
}
