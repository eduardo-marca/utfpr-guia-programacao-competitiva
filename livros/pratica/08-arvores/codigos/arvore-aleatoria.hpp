// Gerador de árvores aleatórias para os testes deste capítulo: o pai do
// vértice i (i >= 1) é um vértice qualquer entre 0 e i - 1, e os rótulos
// são embaralhados. Devolve as arestas com vértices 1..n.
inline vector<pii> arvore_aleatoria(int n, mt19937& rng) {
    vi rot(n);
    iota(all(rot), 1);
    shuffle(all(rot), rng);
    vector<pii> e;
    for (int i = 1; i < n; i++) e.push_back({rot[rng() % i], rot[i]});
    return e;
}
