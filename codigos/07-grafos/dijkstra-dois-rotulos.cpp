// Dijkstra com dois rótulos: para cada vértice, as duas menores
// distâncias que têm ORIGENS (rótulos) diferentes. Pesos não negativos;
// adj[u] = lista de {v, peso}. O((n + m) log n).
struct Rotulo { ll d; int de; };             // de = -1: não existe
using Dois = array<Rotulo, 2>;               // [0].d <= [1].d

// inicio = {distância, vértice, rótulo}. O vértice `proibido` (se != -1)
// nunca é visitado.
vector<Dois> dois_rotulos(const vector<vector<pair<int, ll>>>& adj,
        const vector<tuple<ll, int, int>>& inicio, int proibido = -1) {
    vector<Dois> r(sz(adj), Dois{Rotulo{LLONG_MAX, -1},
                                 Rotulo{LLONG_MAX, -1}});
    using Item = tuple<ll, int, int>;
    priority_queue<Item, vector<Item>, greater<Item>> pq(all(inicio));
    while (!pq.empty()) {
        auto [d, u, de] = pq.top();
        pq.pop();
        if (u == proibido) continue;
        if (r[u][0].de == -1) r[u][0] = {d, de};
        else if (r[u][1].de == -1 && r[u][0].de != de) r[u][1] = {d, de};
        else continue;                       // rótulo repetido ou terceiro
        for (auto [v, w] : adj[u])
            if (r[v][1].de == -1) pq.push({d + w, v, de});
    }
    return r;
}

// Para cada vizinho v de s (grafo simples), o menor caminho de s a v sem
// usar a aresta s-v; -1 se não há. O rótulo é o primeiro vizinho.
map<int, ll> desvios(const vector<vector<pair<int, ll>>>& adj, int s) {
    vector<tuple<ll, int, int>> ini;
    for (auto [v, w] : adj[s]) ini.push_back({w, v, v});
    auto r = dois_rotulos(adj, ini, s);
    map<int, ll> res;
    for (auto [v, w] : adj[s]) {
        Rotulo x = r[v][r[v][0].de == v];    // o melhor com rótulo != v
        res[v] = x.de == -1 ? -1 : x.d;
    }
    return res;
}
