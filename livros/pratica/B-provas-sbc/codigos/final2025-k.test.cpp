// Contra todos os movimentos, com até 4 reis.
#include "scripts/teste_solucao.hpp"
#include "final2025-k.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 400; rep++) {
        int n = al(1, 4), k = al(1, n < 4 ? 3 : 2), lim = al(1, 3);
        set<pii> s;
        while (sz(s) < n) s.insert({al(0, lim), al(0, lim)});
        set<set<pii>> est = {s};
        for (int i = 0; i < k; i++) {
            set<set<pii>> novo;
            for (auto& p : est)
                for (auto [x, y] : p)
                    for (int a = -1; a <= 1; a++)
                        for (int b = -1; b <= 1; b++) {
                            if (p.count({x + a, y + b})) continue;
                            auto q = p;
                            q.erase({x, y}), q.insert({x + a, y + b});
                            novo.insert(q);
                        }
            est = novo;
        }
        int r = 0;
        for (auto& p : est) {
            int x0 = 99, x1 = -99, y0 = 99, y1 = -99;
            for (auto [x, y] : p)
                x0 = min(x0, x), x1 = max(x1, x),
                y0 = min(y0, y), y1 = max(y1, y);
            r = max(r, (x1 - x0 + 1) * (y1 - y0 + 1));
        }
        string e = lin(vi{n, k});
        for (auto [x, y] : s) e += lin(vi{x, y});
        assert(roda(e) == to_string(r) + "\n");
    }
}
