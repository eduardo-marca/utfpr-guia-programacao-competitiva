// Confere a propriedade para todo n: todas as strings aparecem, e
// vizinhas diferem em um bit. Confere também a construção recursiva.
#include "scripts/teste_solucao.hpp"
#include "cses-2205.cpp"
#undef main

vector<string> refletido(int n) {
    if (n == 0) return {""};
    vector<string> a = refletido(n - 1), r;
    for (auto& s : a) r.push_back("0" + s);
    for (int i = sz(a) - 1; i >= 0; i--) r.push_back("1" + a[i]);
    return r;
}

int main() {
    for (int n = 1; n <= 16; n++) {
        istringstream in(roda(to_string(n) + "\n"));
        vector<string> v;
        string s;
        while (in >> s) v.push_back(s);
        assert(sz(v) == (1 << n) && v == refletido(n));
        set<string> distintos(all(v));
        assert(sz(distintos) == (1 << n));
        for (int i = 0; i + 1 < sz(v); i++) {
            int dif = 0;
            for (int j = 0; j < n; j++) dif += v[i][j] != v[i + 1][j];
            assert(dif == 1);
        }
    }
}
