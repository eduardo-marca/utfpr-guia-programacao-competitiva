#include "segtree-iterativa.cpp"
#include "segtree-generica.cpp"
#include "segtree-afim.cpp"
#include "segtree-minimo-contagem.cpp"
#include "segtree-subvetor.cpp"
#include "segtree-parenteses.cpp"
#include "segtree-hash.cpp"
mt19937 rng(2026);
int rnd(int a, int b) { return a + rng() % (b - a + 1); }

void testa_afim() {
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 30);
        vll a(n);
        vector<NoAfim> f(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, MODA - 1), f[i] = {a[i]};
        SegGen<NoAfim, MarcaAfim> s(f);
        for (int k = 0; k < 300; k++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1), op = rnd(0, 2);
            if (op == 0) {
                ll b = rnd(0, MODA - 1), c = rnd(0, MODA - 1);
                s.atualiza(l, r, {b, c});
                for (int i = l; i <= r; i++) a[i] = (b * a[i] + c) % MODA;
            } else if (op == 1) {
                ll v = rnd(0, MODA - 1);
                s.atualiza(l, l, {0, v}), a[l] = v;    // a[l] = v
            } else {
                ll e = 0;
                for (int i = l; i <= r; i++) e = (e + a[i]) % MODA;
                assert(s.consulta(l, r).soma == e);
            }
        }
    }
}

void testa_minimo() {
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 30);
        vll a(n);
        vector<NoMin> f(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 3), f[i] = {a[i], 1};
        SegGen<NoMin, MarcaSoma> s(f);
        for (int k = 0; k < 300; k++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) {
                ll v = rnd(-2, 2);
                s.atualiza(l, r, {v});
                for (int i = l; i <= r; i++) a[i] += v;
            } else {
                ll mn = *min_element(a.begin() + l, a.begin() + r + 1);
                int c = count(a.begin() + l, a.begin() + r + 1, mn);
                NoMin q = s.consulta(l, r);
                assert(q.mn == mn && q.cnt == c);
            }
        }
    }
}

void testa_subvetor() {
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 30);
        vll a(n);
        SegIt<NoSub> s(n, NoSub(), [](NoSub x, NoSub y) { return junta(x, y); });
        for (int i = 0; i < n; i++) a[i] = rnd(-9, 9), s.t[n + i] = folha_sub(a[i]);
        s.build();
        for (int k = 0; k < 200; k++) {
            if (rnd(0, 1)) {
                int i = rnd(0, n - 1);
                a[i] = rnd(-9, 9), s.update(i, folha_sub(a[i]));
            }
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            ll e = 0;
            for (int i = l; i < r; i++) {
                ll c = 0;
                for (int j = i; j < r; j++) c += a[j], e = max(e, c);
            }
            assert(s.query(l, r).melhor == e);
        }
    }
}

int maior_balanceada(const string& s) {          // força bruta por DP
    int n = sz(s);
    vector<vi> d(n + 1, vi(n + 1, 0));           // d[i][j]: s[i..j)
    for (int len = 2; len <= n; len++)
        for (int i = 0; i + len <= n; i++) {
            int j = i + len, b = max(d[i + 1][j], d[i][j - 1]);
            for (int k = i + 1; k < j; k++)
                if (s[i] == '(' && s[k] == ')')
                    b = max(b, 2 + d[i + 1][k] + d[k + 1][j]);
            d[i][j] = b;
        }
    return d[0][n];
}

void testa_parenteses() {
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 16);
        string s(n, '(');
        for (char& c : s) c = rnd(0, 1) ? '(' : ')';
        SegIt<NoPar> st(n, NoPar(), [](NoPar x, NoPar y) { return junta(x, y); });
        for (int i = 0; i < n; i++) st.t[n + i] = folha_par(s[i]);
        st.build();
        for (int k = 0; k < 30; k++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            assert(2 * st.query(l, r).pares == maior_balanceada(s.substr(l, r - l)));
        }
    }
}

void testa_hash() {
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 30);
        string s(n, 'a');
        for (char& c : s) c = 'a' + rnd(0, 1);
        SegIt<NoHash> st(n, NoHash(), [](NoHash x, NoHash y) { return junta(x, y); });
        for (int i = 0; i < n; i++) st.t[n + i] = folha_hash(s[i]);
        st.build();
        for (int k = 0; k < 200; k++) {
            if (rnd(0, 1)) {
                int i = rnd(0, n - 1);
                s[i] = 'a' + rnd(0, 1), st.update(i, folha_hash(s[i]));
            }
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            string u = s.substr(l, r - l), v(u.rbegin(), u.rend());
            NoHash q = st.query(l, r);
            assert((q.h == q.hr) == (u == v));
        }
    }
}

void testa_tempo() {                    // Range Affine Range Sum: n = q = 5e5
    int n = 500000;
    vector<NoAfim> f(n);
    for (auto& x : f) x = {rnd(0, MODA - 1)};
    SegGen<NoAfim, MarcaAfim> s(f);
    ll acc = 0;
    for (int k = 0; k < 500000; k++) {
        int l = rnd(0, n - 1), r = rnd(l, n - 1);
        if (k & 1) s.atualiza(l, r, {rnd(1, MODA - 1), rnd(0, MODA - 1)});
        else acc ^= s.consulta(l, r).soma;
    }
    assert(acc >= 0);
}

int main() {
    testa_afim(), testa_minimo(), testa_subvetor();
    testa_parenteses(), testa_hash();
    auto t0 = chrono::steady_clock::now();
    testa_tempo();
    double seg = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    assert(seg < 3.0);
}
