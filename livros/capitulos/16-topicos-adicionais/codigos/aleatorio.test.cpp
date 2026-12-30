#include "hash-multiconjunto.cpp"
int main() {
    mt19937 g(313);
    for (int t = 0; t < 500; t++) {
        int n = 1 + g() % 30;
        vll a(n);
        for (auto& v : a) v = g() % 6;
        vll s = a;
        sort(all(s));
        int k = g() % n;
        vll c = a;
        assert(quickselect(c, k) == s[k]);
        HashMulti H(a);
        for (int q = 0; q < 50; q++) {
            int l1 = g() % n, r1 = l1 + g() % (n - l1), len = r1 - l1 + 1;
            int l2 = g() % (n - len + 1), r2 = l2 + len - 1;
            vll x(a.begin() + l1, a.begin() + r1 + 1), y(a.begin() + l2, a.begin() + r2 + 1);
            sort(all(x)), sort(all(y));
            assert((x == y) == (H.get(l1, r1) == H.get(l2, r2)));
        }
    }
}
