#include "subconjuntos-automato.cpp"
int main() {
    const ll P = 1000000007;
    {   // texto: blocos a, ab, ba; tamanho 3
        DFA d = determiniza(blocos({"a", "ab", "ba"}, 2));
        assert(sz(d.prox) == 5 && conta_strings(d, 3, P) == 4);
    }
    // texto: "a 3ª letra a partir do fim é b": 4 estados viram 8
    NFA a(4, 2);
    a.ini = 1, a.fim = 8;
    a.liga(0, 0, 0), a.liga(0, 1, 0), a.liga(0, 1, 1);
    for (int q : {1, 2}) for (int c : {0, 1}) a.liga(q, c, q + 1);
    assert(sz(determiniza(a).prox) == 8);
    mt19937 rng(28);
    for (int t = 0; t < 300; t++) {
        vector<string> w(rng() % 4 + 1);
        for (auto& s : w) for (int l = rng() % 4 + 1; l--;) s += char('a' + rng() % 2);
        DFA d = determiniza(blocos(w, 2));
        for (int n = 0; n <= 9; n++) {
            ll c = 0;
            for (int m = 0; m < (1 << n); m++) {
                string s;
                for (int i = 0; i < n; i++) s += char('a' + (m >> i & 1));
                vector<bool> ok(n + 1);
                ok[0] = true;
                for (int i = 0; i < n; i++) if (ok[i]) for (auto& b : w)
                    if (s.compare(i, sz(b), b) == 0) ok[i + sz(b)] = true;
                c += ok[n];
            }
            assert(conta_strings(d, n, P) == c);
        }
    }
}
