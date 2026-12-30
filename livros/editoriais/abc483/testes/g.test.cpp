// Problema G: contra todos os pares de permutações, com N <= 6.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

// Máscara dos escolhidos: k melhores em x e, dos que restam, k melhores em y.
int escolhe(const vector<int>& x, const vector<int>& y, int k) {
    int n = x.size(), m = 0;
    for (int i = 0; i < n; i++)
        if (x[i] < k) m |= 1 << i;
    int faltam = k;
    for (int pos = 0; pos < n && faltam > 0; pos++)
        for (int i = 0; i < n; i++)
            if (y[i] == pos && !(m >> i & 1)) {
                m |= 1 << i;
                faltam--;
                break;
            }
    return m;
}

int main() {
    string e, s;
    int casos = 0;
    for (int n = 2; n <= 6; n++)
        for (int k = 1; 2 * k <= n; k++) {
            vector<int> p(n), q(n);
            iota(p.begin(), p.end(), 0);
            long long total = 0;
            do {
                iota(q.begin(), q.end(), 0);
                do {
                    int a = escolhe(p, q, k), b = escolhe(q, p, k);
                    total += __builtin_popcount(a & ~b);
                } while (next_permutation(q.begin(), q.end()));
            } while (next_permutation(p.begin(), p.end()));
            e += to_string(n) + " " + to_string(k) + "\n";
            s += to_string(total % MOD) + "\n";
            casos++;
        }
    assert(roda(to_string(casos) + "\n" + e) == s);

    // Tamanho máximo: com N = 2K todos são escolhidos, e a resposta é 0.
    assert(roda("1\n1000000 500000\n") == "0\n");
}
