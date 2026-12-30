// Confere o exercício de papel "papel-euler-tour".
// Cole aqui o Euler tour da apostila (euler-tour.cpp):
#include "capitulos/08-arvores/codigos/euler-tour.cpp"

int main() {
    // árvore do exercício (vértices 0..7 = 1..8), filhos em ordem crescente
    vector<pii> e = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}, {6, 7}, {6, 8}};
    vector<vi> adj(8);
    for (auto [a, b] : e) adj[a - 1].push_back(b - 1), adj[b - 1].push_back(a - 1);
    EulerTour E(adj, 0);
    vi ord;
    for (int v : E.ordem) ord.push_back(v + 1);
    assert((ord == vi{1, 2, 4, 5, 3, 6, 7, 8}));
    // (b) subárvore de 3: posições [4, 8); de 2: [1, 4)
    assert(E.tin[2] == 4 && E.tout[2] == 8 && E.tin[1] == 1 && E.tout[1] == 4);
    // (c) 6 é ancestral de 8; 2 não é ancestral de 6
    assert(E.ancestral(5, 7) && !E.ancestral(1, 5));
    // (d) soma da subárvore de 3 com valor = número do vértice: 3+6+7+8
    int s = 0;
    for (int i = E.tin[2]; i < E.tout[2]; i++) s += E.ordem[i] + 1;
    assert(s == 24);
}
