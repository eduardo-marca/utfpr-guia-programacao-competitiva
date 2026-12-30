// Verificador: cada caminho vai de 1 a n pelas arestas dadas, nenhuma
// aresta é usada mais vezes do que aparece, e o número de caminhos é o
// fluxo máximo (força bruta).
#include "scripts/teste_solucao.hpp"
#include "cses-1711.cpp"
#undef main
#include "fluxo-bruto.hpp"

int main() {
    assert(roda("6 7\n1 2\n1 3\n2 6\n3 4\n3 5\n4 6\n5 6\n").substr(0, 2) == "2\n");
    mt19937 rng(1711);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 6 + 2, m = rng() % 12 + 1;
        string in = to_string(n) + " " + to_string(m) + "\n";
        map<pii, int> mult;
        vector<vll> cap(n + 1, vll(n + 1, 0));
        for (int i = 0; i < m; i++) {
            int a = rng() % n + 1, b = rng() % n + 1;
            while (b == a) b = rng() % n + 1;
            mult[{a, b}]++, cap[a][b]++;
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        istringstream out(roda(in));
        int k;
        out >> k;
        assert(k == fluxo_bruto(cap, 1, n));
        for (int i = 0; i < k; i++) {
            int L;
            out >> L;
            vi c(L);
            for (int& x : c) out >> x;
            assert(c[0] == 1 && c.back() == n);
            for (int j = 0; j + 1 < L; j++) assert((--mult[{c[j], c[j + 1]}] >= 0));
        }
    }
}
