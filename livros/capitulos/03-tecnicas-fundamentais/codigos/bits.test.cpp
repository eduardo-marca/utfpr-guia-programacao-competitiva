#include "bits.cpp"
int main() {
    ll m = 0;
    m = liga(m, 3), m = liga(m, 0), m = liga(m, 40);
    assert(tem(m, 3) && tem(m, 40) && !tem(m, 2) && __builtin_popcountll(m) == 3);
    m = desliga(m, 3), m = inverte(m, 2);
    assert(!tem(m, 3) && tem(m, 2) && menor_bit(m) == 1 && menor_bit(12) == 4);
    for (int n = 0; n <= 10; n++) {
        ll total = 0, cnt = 0;
        para_cada_subconjunto(n, [&](int s) {
            cnt++;
            para_cada_submascara(s, [&](int sub) { assert((sub & ~s) == 0); total++; });
        });
        ll tres = 1;
        for (int i = 0; i < n; i++) tres *= 3;
        assert(cnt == (1LL << n) && total == tres);  // soma de 2^|S| = 3^n
    }
    set<int> subs;
    para_cada_submascara(0b1011, [&](int s) { subs.insert(s); });
    assert((subs == set<int>{0, 1, 2, 3, 8, 9, 10, 11}));
}
