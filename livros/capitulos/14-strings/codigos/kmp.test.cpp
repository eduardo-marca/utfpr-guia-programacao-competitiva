#include "kmp.cpp"
#include "kmp-automato.cpp"
#include "z.cpp"
int main() {
    mt19937 rng(139);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 30, m = 1 + rng() % 4;
        int alf = 1 + rng() % 3;
        string s(n, 'a'), p(m, 'a');
        for (char& c : s) c = 'a' + rng() % alf;
        for (char& c : p) c = 'a' + rng() % alf;
        vi pi = prefixo(s), z = funcao_z(s);
        for (int i = 0; i < n; i++) {
            int b = 0;
            for (int k = 1; k <= i; k++) if (s.substr(0, k) == s.substr(i - k + 1, k)) b = k;
            assert(pi[i] == b);
            int zz = 0;
            if (i > 0) while (i + zz < n && s[zz] == s[i + zz]) zz++;
            assert(z[i] == zz);
        }
        vi occ;
        for (int i = 0; i + m <= n; i++) if (s.substr(i, m) == p) occ.push_back(i);
        assert(kmp(p, s) == occ && busca_z(p, s) == occ);
        if (n > 0) {
            int d = 1;
            while (true) {
                bool ok = true;
                for (int i = 0; i + d < n; i++) ok &= s[i] == s[i + d];
                if (ok) break;
                d++;
            }
            assert(periodo(s) == d);
        }
        // autômato: estado após ler s = maior sufixo de s que é prefixo de p
        auto aut = automato_kmp(p);
        int k = 0;
        for (int i = 0; i < n; i++) {
            k = aut[k][s[i] - 'a'];
            int b = 0;
            for (int L = 1; L <= min(m, i + 1); L++)
                if (s.substr(i - L + 1, L) == p.substr(0, L)) b = L;
            assert(k == b);
        }
    }
}
