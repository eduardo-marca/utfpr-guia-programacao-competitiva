// Contra a LIS quadrática em cada caminho.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-c.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62812);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(2, 9);
        vi id(n), pai(n, 0), v(n), ent, resp;
        iota(all(id), 0);
        shuffle(id.begin() + 1, id.end(), rng);     // pais com rótulo maior
        for (int i = 1; i < n; i++) pai[id[i]] = id[al(0, i - 1)];
        for (int i = 1; i < n; i++) ent.push_back(pai[i] + 1);
        for (int& x : v) x = al(1, 7);
        for (int i = 1; i < n; i++) {
            vi c = {i};
            while (c.back()) c.push_back(pai[c.back()]);
            reverse(all(c));
            vi l(sz(c), 1);
            for (int a = 0; a < sz(c); a++)
                for (int b = 0; b < a; b++)
                    if (v[c[b]] < v[c[a]]) l[a] = max(l[a], l[b] + 1);
            resp.push_back(*max_element(all(l)));
        }
        string s = roda(to_string(n) + "\n" + lin(ent) + lin(v)), r = lin(resp);
        r.erase(r.size() - 2, 1);
        assert(s == r);
    }
}
