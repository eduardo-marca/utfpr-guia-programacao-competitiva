// Contra a lista ordenada de todas as permutações, até n = 7.
#include "scripts/teste_solucao.hpp"
#include "final2024-i.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(roda("16 12345678901234\n") ==
           "2 13 8 10 3 15 16 5 11 12 1 9 7 6 14 4 \n");
    for (int n = 1; n <= 7; n++) {
        vi p(n);
        iota(all(p), 1);
        vector<pair<int, vi>> v;
        do {
            int inv = 0;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < i; j++) inv += p[j] > p[i];
            v.push_back({inv, p});
        } while (next_permutation(all(p)));
        sort(all(v));
        for (int k = 1; k <= sz(v); k++)
            assert(roda(lin(vi{n, k})) == lin(v[k - 1].second));
    }
}
