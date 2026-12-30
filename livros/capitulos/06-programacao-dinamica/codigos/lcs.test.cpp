#include "lcs.cpp"
#include "edicao.cpp"
bool subseq(const string& p, const string& s) {
    int k = 0;
    for (char c : s) if (k < sz(p) && p[k] == c) k++;
    return k == sz(p);
}
int main() {
    mt19937 rng(73);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 9, m = rng() % 9;
        string s(n, 'a'), u(m, 'a');
        for (char& c : s) c = 'a' + rng() % 3;
        for (char& c : u) c = 'a' + rng() % 3;
        int best = 0;
        for (int mk = 0; mk < (1 << n); mk++) {
            string p;
            for (int i = 0; i < n; i++) if (mk >> i & 1) p += s[i];
            if (subseq(p, u)) best = max(best, sz(p));
        }
        string r = lcs(s, u);
        assert(sz(r) == best && subseq(r, s) && subseq(r, u));
        // edição por BFS sobre strings (alfabeto abc, tamanho limitado)
        map<string, int> d;
        queue<string> q;
        d[s] = 0, q.push(s);
        while (!q.empty() && !d.count(u)) {
            string x = q.front(); q.pop();
            vector<string> viz;
            for (int i = 0; i <= sz(x); i++)
                for (char c : string("abc")) {
                    viz.push_back(x.substr(0, i) + c + x.substr(i));
                    if (i < sz(x)) { string y = x; y[i] = c; viz.push_back(y); }
                }
            for (int i = 0; i < sz(x); i++) viz.push_back(x.substr(0, i) + x.substr(i + 1));
            // uma sequência ótima de edições nunca precisa passar de max(n, m)
            // letras (basta fazer as remoções antes das inserções)
            for (auto& y : viz) if (sz(y) <= max(n, m) && !d.count(y)) d[y] = d[x] + 1, q.push(y);
        }
        assert(edicao(s, u) == d[u]);
    }
    assert(edicao("love", "movie") == 2 && lcs("AYXT", "AYZXT") == "AYXT");
}
