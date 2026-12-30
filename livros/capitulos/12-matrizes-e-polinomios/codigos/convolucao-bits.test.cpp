// Compara com a convolução direta.
#include "convolucao-bits.cpp"

int main() {
    mt19937 rng(12);
    for (int t = 0; t < 300; t++) {
        int n = 1 << rng() % 7;
        vll a(n), b(n);
        for (ll& x : a) x = rng() % MB;
        for (ll& x : b) x = rng() % MB;
        for (char op : {'^', '&', '|'}) {
            vll c(n, 0);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    int k = op == '^' ? i ^ j : op == '&' ? i & j : i | j;
                    c[k] = (c[k] + a[i] * b[j]) % MB;
                }
            assert(convolucao_bits(a, b, op) == c);
        }
    }
    // exemplo do texto
    vll a = {1, 2, 0, 1};
    vll h = a;
    transforma(h, '^', false);
    assert(h == vll({4, MB - 2, 2, 0}));
    assert(convolucao_bits(a, a, '^') == vll({6, 4, 4, 2}));
}
