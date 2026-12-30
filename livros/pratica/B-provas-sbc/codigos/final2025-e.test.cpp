// Contra a busca em todos os estados.
#include "scripts/teste_solucao.hpp"
#include "final2025-e.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    map<vi, int> memo;
    function<int(vi)> f = [&](vi v) {              // dias para esvaziar v
        sort(all(v));
        v.erase(remove(all(v), 0), v.end());
        if (v.empty()) return 0;
        if (memo.count(v)) return memo[v];
        vi w = v;
        for (int& x : w) x--;
        int r = f(w) + 1;
        for (int i = 0; i < sz(v); i++) {
            w = v, w[i] = 0;
            r = min(r, f(w) + 1);
        }
        return memo[v] = r;
    };
    for (int rep = 0; rep < 1500; rep++) {
        int q = al(1, 12);
        vi x, v, r;
        while (q--) {
            if (!v.empty() && (sz(v) == 5 || !al(0, 2))) {
                int i = al(0, sz(v) - 1);
                x.push_back(-v[i]), v.erase(v.begin() + i);
            } else {
                v.push_back(al(1, 7)), x.push_back(v.back());
            }
            r.push_back(f(v));
        }
        assert(roda(lin(vi{sz(x)}) + lin(x)) == lin(r));
    }
}
