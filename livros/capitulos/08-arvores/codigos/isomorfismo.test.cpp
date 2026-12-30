// Compara com todas as permutações dos vértices, em árvores pequenas.
#include "isomorfismo.cpp"

mt19937 rng(88);
vector<vi> aleatoria(int n) {
    vector<vi> g(n);
    vi p(n);
    iota(all(p), 0), shuffle(all(p), rng);
    for (int v = 1; v < n; v++) {
        int u = rng() % v;
        g[p[u]].push_back(p[v]), g[p[v]].push_back(p[u]);
    }
    return g;
}
// iso[r][s]: há isomorfismo que leva a raiz r de a na raiz s de b?
vector<vi> forca_bruta(const vector<vi>& a, const vector<vi>& b) {
    int n = sz(a);
    vector<vi> ma(n, vi(n)), mb = ma, iso = ma;
    for (int u = 0; u < n; u++) {
        for (int v : a[u]) ma[u][v] = 1;
        for (int v : b[u]) mb[u][v] = 1;
    }
    vi p(n);
    iota(all(p), 0);
    do {
        bool ok = true;
        for (int u = 0; u < n; u++)
            for (int v : a[u]) ok = ok && mb[p[u]][p[v]];
        if (ok)
            for (int r = 0; r < n; r++) iso[r][p[r]] = 1;
    } while (next_permutation(all(p)));
    return iso;
}

int main() {
    int sim = 0;
    for (int t = 0; t < 600; t++) {
        int n = rng() % 6 + 1;
        auto a = aleatoria(n), b = aleatoria(n);
        auto iso = forca_bruta(a, b);
        auto ta = hash_todas(a), tb = hash_todas(b);
        map<vi, int> ids;
        bool algum = false;
        for (int r = 0; r < n; r++)
            for (int s = 0; s < n; s++) {
                algum = algum || iso[r][s];
                assert((ta[r] == tb[s]) == iso[r][s]);
                assert((hash_raiz(a, r)[r] == hash_raiz(b, s)[s]) == iso[r][s]);
                assert((ids_raiz(a, r, ids)[r] == ids_raiz(b, s, ids)[s]) == iso[r][s]);
            }
        assert((hash_livre(a) == hash_livre(b)) == algum);
        sim += algum;
    }
    assert(sim > 50 && sim < 550);
    // caminho de 10^5 vértices: sem estouro de pilha
    int n = 100000;
    vector<vi> c(n);
    for (int i = 1; i < n; i++) c[i].push_back(i - 1), c[i - 1].push_back(i);
    auto h = hash_todas(c);
    assert(h[0] == h[n - 1] && h[3] == h[n - 4] && h[3] != h[4]);
}
