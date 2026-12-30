// Contra a definição: o ponto é extremo em alguma direção.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-g.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62816);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 500; rep++) {
        int n = al(2, 10);
        set<pii> s;
        while (sz(s) < n) s.insert({al(0, 4), al(0, 4)});
        vector<pii> p(all(s)), dir;
        shuffle(all(p), rng);
        string e = to_string(n) + "\n", r;
        for (auto [x, y] : p) e += lin(vi{x, y});
        for (auto a : p)
            for (auto b : p)
                if (a != b) dir.push_back({a.second - b.second, b.first - a.first});
        for (int i = 0; i < n; i++) {
            bool ok = false;
            for (auto [dx, dy] : dir) {
                bool extremo = true;
                for (auto [x, y] : p)
                    extremo &= (x - p[i].first) * dx + (y - p[i].second) * dy <= 0;
                ok |= extremo;
            }
            if (ok) r += (r.empty() ? "" : " ") + to_string(i + 1);
        }
        assert(roda(e) == r + "\n");
    }
}
