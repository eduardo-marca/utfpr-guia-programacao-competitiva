#include "hashing.cpp"
int main() {
    mt19937 rng(137);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 40;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        Hash h(s);
        for (int q = 0; q < 300; q++) {
            int l1 = rng() % n, len = rng() % (n - l1 + 1), l2 = rng() % (n - len + 1);
            bool igual = s.substr(l1, len) == s.substr(l2, len);
            assert(igual == (h.get(l1, l1 + len) == h.get(l2, l2 + len)));
        }
        // hash de substring = hash da string isolada
        int l = rng() % n, r = l + rng() % (n - l + 1);
        assert(Hash(s.substr(l, r - l)).get(0, r - l) == h.get(l, r));
    }
    // "a" e "\0a"-like: o +1 evita que caracteres de código 0 colidam
    assert(Hash(string("\0a", 2)).get(0, 2) != Hash("a").get(0, 1));
    assert(mulmod(MODH - 1, MODH - 1) == 1);
}
