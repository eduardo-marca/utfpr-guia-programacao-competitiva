#include "merge-sort.cpp"
int main() {
    mt19937 rng(37);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 30;
        vll a(n);
        for (ll& v : a) v = rng() % 10;
        ll inv = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) inv += a[i] > a[j];
        vll r = a, tmp(n);
        sort(all(r));
        assert(merge_sort(a, tmp, 0, n) == inv && a == r);
    }
    int n = 200000;
    vll a(n), tmp(n);
    for (int i = 0; i < n; i++) a[i] = n - i;   // decrescente: n(n-1)/2
    assert(merge_sort(a, tmp, 0, n) == (ll)n * (n - 1) / 2);
}
