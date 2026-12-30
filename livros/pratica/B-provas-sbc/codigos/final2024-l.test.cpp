// Contra todos os quadrados latinos de lado até 4.
#include "scripts/teste_solucao.hpp"
#include "final2024-l.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int n = 2; n <= 4; n++) {
        vector<vector<vi>> todos;
        vector<vi> a(n, vi(n, 0));
        function<void(int)> gera = [&](int c) {
            if (c == n * n) { todos.push_back(a); return; }
            int i = c / n, j = c % n;
            for (int v = 1; v <= n; v++) {
                bool ok = true;
                for (int k = 0; k < j; k++) ok &= a[i][k] != v;
                for (int k = 0; k < i; k++) ok &= a[k][j] != v;
                if (ok) a[i][j] = v, gera(c + 1);
            }
            a[i][j] = 0;
        };
        gera(0);
        for (int rep = 0; rep < 150; rep++) {
            int t = al(1, 6);
            string e = lin(vi{n, t});
            vi l(n), c(n);
            iota(all(l), 0), iota(all(c), 0);
            while (t--) {
                int i = al(0, n - 1), j = (i + al(1, n - 1)) % n, k = al(0, 1);
                swap((k ? l : c)[i], (k ? l : c)[j]);
                e += (k ? "R " : "C ") + lin(vi{i + 1, j + 1});
            }
            set<string> bons;
            for (auto& q : todos) {
                bool ok = true;
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++) ok &= q[l[i]][c[j]] == q[i][j];
                string s;
                for (auto& x : q) s += lin(x);
                if (ok) bons.insert(s);
            }
            string r = roda(e);
            assert(bons.empty() ? r == "*\n" : bons.count(r));
        }
    }
}
