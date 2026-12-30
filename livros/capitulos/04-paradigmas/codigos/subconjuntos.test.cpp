#include "subconjuntos.cpp"
int main() {
    for (int n = 0; n <= 8; n++) {
        vector<vi> a = subconjuntos_mascara(n), b, c;
        vi atual;
        subconjuntos_rec(0, n, atual, b);
        assert(sz(a) == (1 << n) && sz(b) == (1 << n));
        sort(all(a)), sort(all(b));
        assert(a == b && unique(all(a)) == a.end());
        vector<bool> usado(n, false);
        permutacoes_rec(n, atual, usado, c);
        vi p(n);
        iota(all(p), 0);
        vector<vi> d;
        do d.push_back(p); while (next_permutation(all(p)));
        assert(c == d);  // a recursão gera em ordem lexicográfica
    }
}
