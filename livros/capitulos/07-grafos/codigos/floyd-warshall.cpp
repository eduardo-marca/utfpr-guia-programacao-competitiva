// Floyd-Warshall: menores distâncias entre TODOS os pares. O(n^3).
// d começa com d[i][i] = 0, d[u][v] = peso da aresta (o menor, se houver
// várias) e INF onde não há aresta. Depois, d[i][i] < 0 indica que i está
// num ciclo negativo. nxt permite refazer os caminhos.
const ll INF = LLONG_MAX / 4;

struct Floyd {
    vector<vll> d;
    vector<vi> nxt;                 // nxt[i][j]: próximo vértice de i a j
    Floyd(vector<vll> d0) : d(d0), nxt(sz(d0), vi(sz(d0), -1)) {
        int n = sz(d);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][j] < INF) nxt[i][j] = j;
        for (int k = 0; k < n; k++)             // k: intermediário permitido
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] < INF && d[k][j] < INF &&
                        d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = max(-INF, d[i][k] + d[k][j]);
                        nxt[i][j] = nxt[i][k];
                    }
    }
    vi caminho(int i, int j) {      // supõe que não há ciclos negativos
        if (nxt[i][j] == -1) return {};
        vi c = {i};
        while (i != j) i = nxt[i][j], c.push_back(i);
        return c;
    }
};
