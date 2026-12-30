// Pontes, pontos de articulação e componentes biconexas (grafo não
// dirigido; arestas paralelas permitidas). Arestas são numeradas pela
// ordem de inserção. O(n + m). Recursivo.
struct Pontes {
    int n, t = 0;
    vector<vector<pii>> adj;                   // {vizinho, id da aresta}
    vector<pii> arestas;
    vi tin, low, pilha_arestas;
    vector<bool> ponte, articulacao;
    vector<vi> blocos;                         // ids das arestas de cada bloco
    Pontes(int n) : n(n), adj(n) {}
    void add(int u, int v) {
        adj[u].push_back({v, sz(arestas)});
        adj[v].push_back({u, sz(arestas)});
        arestas.push_back({u, v});
    }
    void dfs(int u, int aresta_pai) {
        tin[u] = low[u] = t++;
        int filhos = 0;
        for (auto [v, id] : adj[u]) {
            if (id == aresta_pai) continue;     // não volta pela mesma aresta
            if (tin[v] == -1) {
                pilha_arestas.push_back(id);
                dfs(v, id), filhos++;
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) ponte[id] = true;
                if (low[v] >= tin[u]) {         // u separa a subárvore de v
                    if (aresta_pai != -1 || filhos > 1) articulacao[u] = true;
                    blocos.push_back({});       // fecha um bloco
                    int e;
                    do {
                        e = pilha_arestas.back(); pilha_arestas.pop_back();
                        blocos.back().push_back(e);
                    } while (e != id);
                }
            } else if (tin[v] < tin[u]) {       // aresta de retorno
                low[u] = min(low[u], tin[v]);
                pilha_arestas.push_back(id);
            }
        }
    }
    // árvore bloco-vértice: nós 0..n-1 são os vértices e n+b o bloco b;
    // cada bloco liga-se aos seus vértices. É uma floresta, e o caminho
    // entre u e v passa pelas articulações que os separam.
    vector<vi> arvore_blocos() {
        vector<vi> t(n + sz(blocos));
        for (int b = 0; b < sz(blocos); b++) {
            vi vs;
            for (int e : blocos[b])
                vs.push_back(arestas[e].first), vs.push_back(arestas[e].second);
            sort(all(vs)), vs.erase(unique(all(vs)), vs.end());
            for (int v : vs) t[n + b].push_back(v), t[v].push_back(n + b);
        }
        return t;
    }
    void resolve() {
        tin.assign(n, -1), low.assign(n, 0);
        ponte.assign(sz(arestas), false), articulacao.assign(n, false);
        blocos.clear();
        for (int v = 0; v < n; v++)
            if (tin[v] == -1) dfs(v, -1);
    }
};
