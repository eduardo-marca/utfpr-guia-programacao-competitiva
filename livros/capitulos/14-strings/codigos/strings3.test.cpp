#include "suffix-automaton.cpp"
#include "eertree.cpp"
#include "lyndon.cpp"
bool palin(const string& s) { return string(s.rbegin(), s.rend()) == s; }
int main() {
    mt19937 rng(14);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 25, alf = 1 + rng() % 3;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % alf;
        // autômato de sufixos
        SAM sam(s);
        set<string> subs;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++) subs.insert(s.substr(i, l));
        assert(sam.distintas() == sz(subs));
        assert(sz(sam.st) <= max(2 * n - 1, 2));        // n = 1: 2 estados
        for (int k = 0; k < 20; k++) {
            string p(1 + rng() % 4, 'a');
            for (char& c : p) c = 'a' + rng() % alf;
            ll e = 0;
            for (int i = 0; i + sz(p) <= n; i++) e += s.compare(i, sz(p), p) == 0;
            assert(sam.ocorrencias(p) == e);
            string u(1 + rng() % 25, 'a');
            for (char& c : u) c = 'a' + rng() % alf;
            int best = 0;
            for (int i = 0; i < sz(u); i++) for (int l = 1; i + l <= sz(u); l++)
                if (subs.count(u.substr(i, l))) best = max(best, l);
            assert(sam.lcs(u) == best);
        }
        // eertree
        Eertree et;
        for (int i = 0; i < n; i++) {
            int v = et.adiciona(s[i]);
            int e = 0;                                // maior sufixo palíndromo
            for (int l = 1; l <= i + 1; l++) if (palin(s.substr(i + 1 - l, l))) e = l;
            assert(et.t[v].len == e);
        }
        map<string, ll> pal;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++)
            if (palin(s.substr(i, l))) pal[s.substr(i, l)]++;
        assert(et.distintos() == sz(pal));
        et.ocorrencias();
        for (int v = 2; v < sz(et.t); v++) {
            // reconstrói o palíndromo do nó a partir de uma ocorrência
            int len = et.t[v].len;
            bool achou = false;
            for (auto& [p, c] : pal) if (sz(p) == len && c == et.t[v].cnt) achou = true;
            assert(achou);
        }
        // Lyndon
        vi ini = lyndon(s);
        vector<string> fat;
        for (int i = 0; i < sz(ini); i++) fat.push_back(s.substr(ini[i], (i + 1 < sz(ini) ? ini[i + 1] : n) - ini[i]));
        string junta;
        for (auto& w : fat) {
            junta += w;
            for (int k = 1; k < sz(w); k++) assert(w < w.substr(k));
        }
        assert(junta == s);
        for (int i = 0; i + 1 < sz(fat); i++) assert(fat[i] >= fat[i + 1]);
        // rotação mínima
        int bi = 0;
        string bs = s;
        for (int i = 1; i < n; i++) {
            string r = s.substr(i) + s.substr(0, i);
            if (r < bs) bs = r, bi = i;
        }
        int r = rotacao_minima(s);
        assert(s.substr(r) + s.substr(0, r) == bs && r == bi);
    }
}
