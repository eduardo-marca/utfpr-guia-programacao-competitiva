// Confere se o ciclo é fechado e se o resto continua conexo.
#include "scripts/teste_solucao.hpp"
#include "final2024-b.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 3000;) {
        int n = al(4, 9), m = 0;
        vector<pii> e = {{0, 0}};
        vi grau(n + 1, 0);
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if (al(0, 2)) e.push_back({i, j}), m++, grau[i]++, grau[j]++;
        auto conexo = [&](const vi& fora) {
            vi c(n + 1);
            iota(all(c), 0);
            for (int i = 1; i <= m; i++)
                if (!count(all(fora), i)) {
                    int a = c[e[i].first], b = c[e[i].second];
                    for (int& x : c) if (x == a) x = b;
                }
            return set<int>(c.begin() + 1, c.end()).size() == 1;
        };
        int g = *min_element(grau.begin() + 1, grau.end());
        if (g < 3 || !conexo({})) continue;
        rep++;
        string s = lin(vi{n, m});
        for (int i = 1; i <= m; i++) s += lin(vi{e[i].first, e[i].second});
        istringstream in(roda(s));
        int k;
        in >> k;
        vi c(k);
        for (int& x : c) in >> x;
        assert(k >= 3 && sz(set<int>(all(c))) == k && conexo(c));
        bool ok = false;
        for (int ini : {e[c[0]].first, e[c[0]].second}) {
            int v = ini;
            for (int x : c) {
                if (v == e[x].first) v = e[x].second;
                else if (v == e[x].second) v = e[x].first;
                else v = -1;
            }
            ok |= v == ini;
        }
        assert(ok);
    }
}
