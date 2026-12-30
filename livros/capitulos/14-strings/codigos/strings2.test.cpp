#include "trie.cpp"
#include "aho-corasick.cpp"
#include "suffix-array.cpp"
#include "manacher.cpp"
string aleat(mt19937& rng, int n, int alf) {
    string s;
    for (int i = 0; i < n; i++) s += char('a' + rng() % alf);
    return s;
}
int main() {
    mt19937 rng(271);
    for (int t = 0; t < 300; t++) {
        // trie
        Trie tr;
        vector<string> ws;
        for (int i = 0; i < 20; i++) { ws.push_back(aleat(rng, rng() % 5, 3)); tr.insere(ws.back()); }
        for (int q = 0; q < 30; q++) {
            string p = aleat(rng, rng() % 5, 3);
            int c1 = 0, c2 = 0;
            for (auto& w : ws) { c1 += w == p; c2 += w.compare(0, p.size(), p) == 0 && w.size() >= p.size(); }
            assert(tr.conta(p) == c1 && tr.com_prefixo(p) == c2);
        }
        // trie XOR com remoções
        TrieXor tx;
        multiset<int> ms;
        for (int q = 0; q < 60; q++) {
            int x = rng() % 64;
            if (!ms.empty() && rng() % 3 == 0) { int y = *ms.begin(); ms.erase(ms.begin()); tx.add(y, -1); }
            else ms.insert(x), tx.add(x, +1);
            if (!ms.empty()) {
                int best = 0;
                for (int y : ms) best = max(best, x ^ y);
                assert(tx.max_xor(x) == best);
            }
        }
        // Aho-Corasick
        string texto = aleat(rng, 1 + rng() % 40, 2);
        int np = 1 + rng() % 6;
        vector<string> ps(np);
        Aho aho;
        for (int i = 0; i < np; i++) ps[i] = aleat(rng, 1 + rng() % 4, 2), aho.insere(ps[i], i);
        aho.constroi();
        vll cnt = aho.conta(texto, np);
        for (int i = 0; i < np; i++) {
            ll c = 0;
            for (size_t j = 0; j + ps[i].size() <= texto.size(); j++) c += texto.compare(j, ps[i].size(), ps[i]) == 0;
            assert(cnt[i] == c);
        }
        // suffix array, LCP, substrings distintas
        string s = aleat(rng, rng() % 30, 1 + rng() % 3);
        int n = sz(s);
        vi sa = suffix_array(s), esp(n);
        iota(all(esp), 0);
        sort(all(esp), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        assert(sa == esp);
        vi lcp = kasai(s, sa);
        for (int i = 0; i + 1 < n; i++) {
            int h = 0;
            while (sa[i] + h < n && sa[i + 1] + h < n && s[sa[i] + h] == s[sa[i + 1] + h]) h++;
            assert(lcp[i] == h);
        }
        set<string> sub;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++) sub.insert(s.substr(i, l));
        assert(substrings_distintas(s) == sz(sub));
        // Manacher
        auto pal = [&](int i, int l) { for (int k = 0; k < l / 2; k++) if (s[i + k] != s[i + l - 1 - k]) return false; return true; };
        int best = 0;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++) if (pal(i, l)) best = max(best, l);
        auto [ini, tam] = maior_palindromo(s);
        assert(tam == best && (tam == 0 || pal(ini, tam)));
        vi d = manacher(s);                         // raio em cada centro
        for (int i = 0; i < sz(d); i++) {
            int l = d[i] - 1, st = (i - d[i] + 1) / 2;
            assert(l >= 0 && st + l <= n && (l == 0 || pal(st, l)));
            // não estende
            if (st > 0 && st + l < n) assert(s[st - 1] != s[st + l]);
        }
    }
}
