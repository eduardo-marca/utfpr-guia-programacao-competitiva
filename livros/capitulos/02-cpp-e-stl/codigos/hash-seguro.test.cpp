#include "hash-seguro.cpp"
int main() {
    unordered_map<ll, int, HashSeguro> m;
    map<ll, int> ref;
    mt19937_64 rng(1);
    for (int i = 0; i < 200000; i++) {
        ll x = (ll)(rng() % 5000) * 1048576;  // múltiplos de 2^20
        m[x]++, ref[x]++;
    }
    assert(m.size() == ref.size());
    for (auto& [k, v] : ref) assert(m[k] == v);
    unordered_set<pair<ll, ll>, HashSeguro> s;
    s.insert({1, 2}), s.insert({2, 1}), s.insert({1, 2});
    assert(s.size() == 2);
}
