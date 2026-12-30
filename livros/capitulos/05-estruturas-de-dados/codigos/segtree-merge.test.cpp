#include "segtree-merge.cpp"
int main() {
    {   // figura do texto: {0, 2} + {2, 3} em [0, 4)
        SegJunta s(4);
        int a = s.junta(s.cria(0), s.cria(2)), b = s.junta(s.cria(2), s.cria(3));
        int r = s.junta(a, b);
        assert(s.t[r].cnt == 4 && s.t[s.t[r].e].cnt == 1 && s.t[s.t[r].d].cnt == 3);
        vi v;
        for (int k = 0; k < 4; k++) v.push_back(s.kesimo(r, k));
        assert(v == vi({0, 2, 2, 3}));
    }
    mt19937 rng(22);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 30 + 1, C = rng() % 20 + 1;
        vi pai(n, -1), val(n), k(n), perm(n);
        iota(all(perm), 0), shuffle(all(perm), rng);
        for (int i = 1; i < n; i++) pai[perm[i]] = perm[rng() % i];
        for (int& x : val) x = rng() % C;
        for (int& x : k) x = rng() % 6;
        vector<vi> sub(n);
        for (int v = 0; v < n; v++) for (int u = v; u != -1; u = pai[u]) sub[u].push_back(val[v]);
        vi r = kesimo_subarvore(pai, val, C, k);
        SegJunta s(C);
        for (int v = 0; v < n; v++) {
            sort(all(sub[v]));
            assert(r[v] == (k[v] < sz(sub[v]) ? sub[v][k[v]] : -1));
            int no = 0;
            for (int x : sub[v]) no = s.junta(no, s.cria(x));
            for (int x = 0; x <= C; x++)
                assert(s.menores(no, x) == lower_bound(all(sub[v]), x) - sub[v].begin());
        }
    }
}
