// Confere o exercício de papel "papel-konig".
// Cole aqui o Hopcroft-Karp da apostila (hopcroft-karp.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/hopcroft-karp.cpp"

int main() {
    // esquerda 1..4 (índices 0..3), direita A..D (índices 0..3)
    vector<vi> adj = {{0, 1}, {0}, {0}, {2, 3}};
    HopcroftKarp hk(4, 4, adj);
    // (a) emparelhamento máximo 3 (2 e 3 disputam o A)
    assert(hk.resolve() == 3);
    // (b) cobertura por vértices {1, 4, A}: toca todas as arestas
    vector<bool> cobre_e = {true, false, false, true};
    vector<bool> cobre_d = {true, false, false, false};
    for (int u = 0; u < 4; u++)
        for (int v : adj[u]) assert(cobre_e[u] || cobre_d[v]);
    // (c) independente máximo = 8 - 3 = 5: {2, 3, B, C, D}
    int indep = 0;
    for (bool x : cobre_e) indep += !x;
    for (bool x : cobre_d) indep += !x;
    assert(indep == 5);
}
