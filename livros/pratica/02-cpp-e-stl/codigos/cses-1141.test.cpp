// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cses-1141.cpp"
#undef main

int main() {
    assert(roda("9\n4 1 4 2 3 1 5 2 6\n") == "5\n");
    // o erro do texto: sem o teste "it->second >= l", l pode voltar
    // para trás; em 1 2 2 1 isso dá 3 em vez de 2
    {
        vi a = {1, 2, 2, 1};
        map<int, int> u;
        int l = 0, m = 0;
        for (int r = 0; r < 4; r++) {
            if (u.count(a[r])) l = u[a[r]] + 1;
            u[a[r]] = r, m = max(m, r - l + 1);
        }
        assert(m == 3 && roda("4\n1 2 2 1\n") == "2\n");
    }
    mt19937 rng(1141);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 12 + 1;
        vi a(n);
        string in = to_string(n) + "\n";
        for (int& x : a) x = rng() % 6 + 1, in += to_string(x) + " ";
        int m = 0;
        for (int l = 0; l < n; l++) {
            set<int> s;
            for (int r = l; r < n && !s.count(a[r]); r++) s.insert(a[r]);
            m = max(m, sz(s));
        }
        assert(roda(in + "\n") == to_string(m) + "\n");
    }
}
