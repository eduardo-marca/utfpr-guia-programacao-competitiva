// Contra a gramática, em todos os trechos.
#include "scripts/teste_solucao.hpp"
#include "final2023-l.cpp"
#undef main

int main() {
    mt19937 rng(1);
    ll achou = 0;
    for (int rep = 0; rep < 4000; rep++) {
        int n = rng() % 12 + 1;
        string s;
        const vector<string> peca = {"a", "b", "+", "*", "(", ")", "(a)", "a*"};
        while (sz(s) < n) s += peca[rng() % 8];
        n = sz(s);
        vector<vector<bool>> v(n, vector<bool>(n, false));
        int r = 0;
        for (int t = 1; t <= n; t++)
            for (int i = 0; i + t <= n; i++) {
                int j = i + t - 1;
                bool ok = true;
                for (int k = i; k <= j; k++) ok &= bool(isalpha(s[k]));
                if (t > 2 && s[i] == '(' && s[j] == ')' && v[i + 1][j - 1])
                    ok = true;
                for (int k = i + 1; k < j; k++)
                    if ((s[k] == '+' || s[k] == '*') && v[i][k - 1] &&
                        v[k + 1][j]) ok = true;
                v[i][j] = ok;
                r += ok;
                achou += ok && s[i] == '(';
            }
        assert(roda(s) == to_string(r) + "\n");
    }
    assert(achou > 500);
}
