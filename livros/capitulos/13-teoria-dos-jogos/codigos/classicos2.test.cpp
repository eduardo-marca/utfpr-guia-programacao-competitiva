#include "chomp.cpp"
#include "hackenbush.cpp"
#include "hackenbush-rb.cpp"
#include "mock-turtles.cpp"
mt19937 rng(1313);
int mex_v(set<int>& s) { int m = 0; while (s.count(m)) m++; return m; }

void testa_chomp() {
    // pelo roubo de estratégia, todo tabuleiro maior que 1 x 1 é N
    for (int r = 1; r <= 7; r++)
        for (int c = 1; c <= 7; c++) {
            pii j = chomp(vi(c, r));
            assert((r * c > 1) == (j.first != -1));
        }
    // quadrado n x n: comer (1, 1) deixa um L simétrico, que é P
    for (int n = 2; n <= 7; n++) {
        vi h(n, 1);
        h[0] = n;
        assert(chomp(h).first == -1);
    }
    // 2 x n: deixar a linha de baixo uma casa maior que a de cima é P
    for (int n = 1; n <= 9; n++) {
        vi h(n, 2);
        h[n - 1] = 1;
        assert(chomp(h).first == -1);
    }
}

// força bruta: arestas vivas numa máscara; Grundy por mex
int n_bf;
vector<pii> ar_bf;
map<int, int> memo_bf;
int limpa(int m) {                    // tira o que não alcança o chão (0)
    vector<bool> vis(n_bf, false);
    vis[0] = true;
    for (bool mudou = true; mudou;) {
        mudou = false;
        for (int e = 0; e < sz(ar_bf); e++)
            if (m >> e & 1) {
                auto [u, v] = ar_bf[e];
                if (vis[u] != vis[v]) vis[u] = vis[v] = true, mudou = true;
            }
    }
    for (int e = 0; e < sz(ar_bf); e++)
        if ((m >> e & 1) && !vis[ar_bf[e].first]) m ^= 1 << e;
    return m;
}
int grundy_bf(int m) {
    if (memo_bf.count(m)) return memo_bf[m];
    set<int> s;
    for (int e = 0; e < sz(ar_bf); e++)
        if (m >> e & 1) s.insert(grundy_bf(limpa(m ^ (1 << e))));
    return memo_bf[m] = mex_v(s);
}
void testa_hackenbush() {
    for (int t = 0; t < 3000; t++) {
        n_bf = 1 + rng() % 5;
        int m = rng() % 8;
        ar_bf.clear(), memo_bf.clear();
        for (int e = 0; e < m; e++) ar_bf.push_back({rng() % n_bf, rng() % n_bf});
        assert(hackenbush(n_bf, ar_bf) == grundy_bf(limpa((1 << m) - 1)));
    }
    assert(hackenbush(4, {{0, 1}, {1, 2}, {2, 3}}) == 3);    // bambu = Nim
}

// força bruta partidária: Left apaga 'B', Right apaga 'R'
map<pair<vector<string>, int>, bool> memo_rb;
bool vence_rb(vector<string> s, int quem) {   // quem: 0 = Left, 1 = Right
    sort(all(s));
    auto key = make_pair(s, quem);
    if (memo_rb.count(key)) return memo_rb[key];
    char cor = quem == 0 ? 'B' : 'R';
    bool w = false;
    for (int i = 0; i < sz(s) && !w; i++)
        for (int p = 0; p < sz(s[i]) && !w; p++)
            if (s[i][p] == cor) {
                vector<string> t = s;
                t[i] = s[i].substr(0, p);
                w = !vence_rb(t, 1 - quem);
            }
    return memo_rb[key] = w;
}
void testa_rb() {
    assert(valor_talo("BR") == (i128)1 << 99);              // 1/2
    assert(valor_talo("BRR") == (i128)1 << 98);             // 1/4
    for (int t = 0; t < 2000; t++) {
        int k = 1 + rng() % 3;
        vector<string> s(k);
        i128 v = 0;
        for (auto& x : s) {
            int len = rng() % 5;
            for (int i = 0; i < len; i++) x += rng() % 2 ? 'B' : 'R';
            v += valor_talo(x);
        }
        bool l = vence_rb(s, 0), r = vence_rb(s, 1);
        if (v > 0) assert(l && !r);
        else if (v < 0) assert(!l && r);
        else assert(!l && !r);
    }
}

void testa_mock() {
    int N = 10;
    vi g(1 << N, 0);
    for (int m = 1; m < (1 << N); m++) {
        set<int> s;
        for (int a = 0; a < N; a++) {
            if (!(m >> a & 1)) continue;          // a: a mais à direita, cara
            int b0 = m ^ (1 << a);
            s.insert(g[b0]);
            for (int b = 0; b < a; b++) {
                s.insert(g[b0 ^ (1 << b)]);
                for (int c = 0; c < b; c++) s.insert(g[b0 ^ (1 << b) ^ (1 << c)]);
            }
        }
        g[m] = mex_v(s);
        ll x = 0;
        for (int a = 0; a < N; a++) if (m >> a & 1) x ^= mock_turtles(a);
        assert(g[m] == x);
    }
}

int main() { testa_chomp(), testa_hackenbush(), testa_rb(), testa_mock(); }
