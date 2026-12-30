#include "ordered-set.cpp"
int main() {
    ordered_set<int> s;
    set<int> ref;
    mt19937 rng(7);
    for (int it = 0; it < 20000; it++) {
        int x = rng() % 1000;
        if (rng() % 3) s.insert(x), ref.insert(x);
        else s.erase(x), ref.erase(x);
        if (it % 100 == 0) {
            vector<int> v(all(ref));
            assert(sz(s) == sz(v));
            for (int k = 0; k < sz(v); k++) assert(*s.find_by_order(k) == v[k]);
            for (int y = -1; y <= 1000; y += 37)
                assert((int)s.order_of_key(y) == lower_bound(all(v), y) - v.begin());
        }
    }
    ordered_set<pii> ms;  // multiconjunto: pares {valor, id}
    ms.insert({5, 0}), ms.insert({5, 1}), ms.insert({2, 2});
    assert(ms.order_of_key({5, -1}) == 1 && ms.find_by_order(2)->first == 5);
}
