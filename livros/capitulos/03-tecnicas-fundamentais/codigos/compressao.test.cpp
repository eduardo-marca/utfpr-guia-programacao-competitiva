#include "compressao.cpp"
int main() {
    vll a = {1000000000, -5, 42, -5, 7};
    vll orig = a;
    vll vals = comprimir(a);
    assert((a == vll{3, 0, 2, 0, 1}));
    for (int i = 0; i < sz(a); i++) assert(vals[a[i]] == orig[i]);
    mt19937 rng(9);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 20;
        vll b(n);
        for (ll& x : b) x = (ll)(rng() % 10) * 1000000007LL - 3;
        vll c = b;
        vll v = comprimir(c);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) assert((b[i] < b[j]) == (c[i] < c[j]));
        assert(*max_element(all(c)) == sz(v) - 1);
    }
}
