// Contra todas as ocupações de até 12 lugares.
#include "scripts/teste_solucao.hpp"
#include "final2024-f.cpp"
#undef main

int main() {
    for (int n = 1; n <= 12; n++) {
        vector<set<string>> v(n + 1);
        for (int m = 0; m < 1 << n; m++) {
            string s(n, '-');
            for (int i = 0; i < n; i++) if (m >> i & 1) s[i] = 'X';
            string t = "-" + s + "-";
            if (t.find("XX") == string::npos && t.find("---") == string::npos)
                v[__builtin_popcount(m)].insert(s + "\n");
        }
        for (int k = 1; k <= n; k++) {
            string r = roda(to_string(k) + " " + to_string(n) + "\n");
            assert(v[k].empty() ? r == "*\n" : v[k].count(r));
        }
    }
}
