#include "treap.cpp"
#include "treap-implicita.cpp"
int main() {
    mt19937 rng(9);
    for (int t = 0; t < 100; t++) {
        Treap tr;
        multiset<ll> s;
        for (int k = 0; k < 300; k++) {
            ll x = rng() % 30;
            int op = rng() % 4;
            if (op == 0) tr.insere(x), s.insert(x);
            else if (op == 1) {
                tr.apaga(x);
                auto it = s.find(x);
                if (it != s.end()) s.erase(it);
            } else if (op == 2) {
                assert(tr.menores(x) == (int)distance(s.begin(), s.lower_bound(x)));
            } else if (!s.empty()) {
                int j = rng() % sz(s);
                assert(tr.kth(j) == *next(s.begin(), j));
            }
        }
    }
    for (int t = 0; t < 100; t++) {
        TreapImp tr;
        vll a;
        for (int k = 0; k < 300; k++) {
            int op = rng() % 5;
            if (op == 0 || a.empty()) {
                int p = rng() % (sz(a) + 1);
                ll v = (ll)(rng() % 21) - 10;
                tr.insere(p, v), a.insert(a.begin() + p, v);
                continue;
            }
            int l = rng() % sz(a), r = rng() % sz(a);
            if (l > r) swap(l, r);
            if (op == 1) tr.apaga(l), a.erase(a.begin() + l);
            else if (op == 2) tr.inverte(l, r), reverse(a.begin() + l, a.begin() + r + 1);
            else if (op == 3) {
                ll v = (ll)(rng() % 11) - 5;
                tr.somar(l, r, v);
                for (int i = l; i <= r; i++) a[i] += v;
            } else {
                ll e = 0;
                for (int i = l; i <= r; i++) e += a[i];
                assert(tr.soma(l, r) == e);
            }
            assert(tr.seq() == a);
        }
    }
}
