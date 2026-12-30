// Contra todas as trilhas, para n de 2 a 5.
#include "scripts/teste_solucao.hpp"
#include "final2025-a.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int n = 2; n <= 5; n++) {
        vector<vi> todas;
        vi t;
        set<pii> us;
        int m = n * (n - 1) / 2;
        function<void()> anda = [&]() {
            if (sz(us) == m) { todas.push_back(t); return; }
            for (int x = 1; x <= n; x++) {
                pii a = minmax(x, t.back());
                if (x == t.back() || us.count(a)) continue;
                us.insert(a), t.push_back(x);
                anda();
                us.erase(a), t.pop_back();
            }
        };
        for (int x = 1; x <= n; x++) t = {x}, anda();
        int sim = 0;
        for (int rep = 0; rep < 1500; rep++) {
            vi l, r;
            if (!todas.empty() && rep % 3) {       // recorta uma válida
                vi v = todas[rng() % sz(todas)];
                int i = al(0, m + 1), j = al(i, m + 1);
                l.assign(v.begin(), v.begin() + i);
                r.assign(v.begin() + j, v.end());
                if (rep % 3 == 2 && !r.empty()) r[al(0, sz(r) - 1)] = al(1, n);
            } else {
                for (int i = al(0, 3); i--;) l.push_back(al(1, n));
                for (int i = al(0, 3); i--;) r.push_back(al(1, n));
            }
            bool ok = false;
            for (auto& v : todas)
                ok |= sz(l) + sz(r) <= m + 1 && equal(all(l), v.begin()) &&
                      equal(all(r), v.end() - sz(r));
            string e = lin(vi{n}) + to_string(sz(l)) + " " + lin(l) +
                       to_string(sz(r)) + " " + lin(r);
            assert(roda(e) == (ok ? "Y\n" : "N\n"));
            sim += ok;
        }
        assert(n == 4 || sim > 300);
    }
}
