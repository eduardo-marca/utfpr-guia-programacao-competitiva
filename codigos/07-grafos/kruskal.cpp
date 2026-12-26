// Kruskal: árvore geradora mínima (AGM). arestas = {peso, u, v}.
// Devolve {custo, arestas escolhidas}; se o grafo for desconexo, as
// arestas formam uma floresta (menos de n - 1 arestas). O(m log m).
// Tem um Union-Find mínimo embutido (ver o Capítulo 5).
pair<ll, vector<tuple<ll, int, int>>>
kruskal(int n, vector<tuple<ll, int, int>> arestas) {
    vi pai(n);
    iota(all(pai), 0);
    function<int(int)> find = [&](int x) {
        return pai[x] == x ? x : pai[x] = find(pai[x]);
    };
    sort(all(arestas));                         // da mais leve à mais pesada
    ll custo = 0;
    vector<tuple<ll, int, int>> usadas;
    for (auto [w, u, v] : arestas) {
        int a = find(u), b = find(v);
        if (a == b) continue;                   // formaria ciclo
        pai[a] = b, custo += w;
        usadas.push_back({w, u, v});
    }
    return {custo, usadas};
}
